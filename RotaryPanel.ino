/* ----------------------------------------------------------------------------
Rotary panel for OpenSoar/XCSoar, emulates a keyboard and mouse
hardware is 3 pushbuttons and 2 rotary encoders with push buttons, connected
between pins of an Arduino Leonardo and GND

Button layout Stefly Rotary Panel (3 button type with 2 rotary encoder) as shown on
https://www.stefly.aero/product-category/stick_input_unit/rotary_modules (left hand side)

the code is started wit the OpenVario script 'Stick_Remote_Control_20170429.ino'
available at http://ftp.openvario.org/Stick_Remote_Control_20170429.ino (see:
https://www.openvario.org/doku.php?id=projects:remote_00:top)

The panel is the same device as the SteFly Remote Stick, only with two rotary
encoders instead of the joystick. Everything that is not specific to the
encoders - serial protocol, layout framework and EEPROM, watchdog, reset log,
USB recovery, Click/LongClick/DblClick handling - comes from the
SteFlyRemoteCore library, which the Remote Stick uses as well, so both devices
behave the same. The layouts in layouts/ belong to the panel; only the basic
layout comes from the library.

the sketch uses libraries from
* SteFlyRemoteCore (shared core of the SteFly remote devices)
* https://github.com/thomasfredericks/Bounce2  - part of PushButton
* https://github.com/r89m/Button               - part of PushButton
* https://github.com/r89m/PushButton
// The rotary encoder library:
* http://www.pjrc.com/teensy/td_libs_Encoder.html
-----------------------------------------------------------------------------*/

#include <Mouse.h>
#include <Keyboard.h>
#include <PushButton.h>
#include <EEPROM.h>
#include <Encoder.h>
// Only the layout rows 0..btnEnter are push buttons here. The rows of the
// joystick directions are driven by the rotary encoders instead.
#define REMOTE_PUSHBUTTON_COUNT (btnEnter + 1)
// In mouse mode the right knob is the right mouse button, the left knob the
// left one.
#define REMOTE_STF_MOUSE_RIGHT
// The panel has the setting Knobs, see RemoteSettings.h and keyRow().
#define REMOTE_KNOBS
// The panel resets with a long press of Fn instead of the left knob, whose
// pressed turn must not be cut short by a reset, and the long key of a
// knob is sent on its release, only if it was not turned (RemoteCore.h).
#define REMOTE_RESET_ROW btnFn
#define REMOTE_LONG_ON_RELEASE ((1 << btnSTF) | (1 << btnEnter))
#include <SteFlyRemoteCore.h>

const char* Device  = "Rotary Panel (SteFly)";
const char* Date    = __DATE__;
const char* Version = "v4.4.0";

// The name of the sketch, written out instead of taken from __FILE__:
// __FILE__ holds the whole build path, and taking the name from it only
// pointed behind the folders, while the whole path stayed in RAM, around
// 100 bytes depending on where the sketch was built.  The Remote Stick
// cannot spare that RAM.
const char* FileName  = "RotaryPanel.ino";

// Written to a blank EEPROM on the first start.
const char DefaultSerialNumber[] = "SF-SRP:00001";  // SteFly Rotary Panel

// Factory values of the user settings (see RemoteSettings.h), changeable from
// OpenSoar: double click window 250 ms and long press 900 ms like the stick;
// in mouse mode one encoder count moves the cursor by a quarter of the
// layout's distance (MouseStep 1 = 1 pixel with the shipped layouts).  The
// mouse acceleration is fixed at 1 for now (see RemoteSettings.h).
const RemoteSettings default_settings = { 250, 900, 1, 1, 0 };

// The direction rows of the shared layouts hold the pins of the encoders
// and the keys of their turns; on the panel they are named after the knob
// and the direction of the turn.  The left knob (push button = Enter) is
// wired to the pins of the rows joyLeft/joyRight, the right knob (push
// button = STF) to those of joyUp/joyDown.  Measured on the panel: turning
// the left knob clockwise lets its count fall, turning the right knob
// clockwise lets its count rise.  The layout table writes the keys of the
// knobs under these names (see LAYOUTS.md).
//
// Up to 4.2 the sketch took the encoder of joyUp/joyDown for the left knob
// and paired it with Enter, so pressing the left knob dropped the turns of
// the right one and the other way round.
enum {
       encLeftCW   = joyRight,  encLeftCCW  = joyLeft,
       encRightCW  = joyUp,     encRightCCW = joyDown
};

// Factory wiring of the panel, see RemoteEEprom.h (pin config block).
// The push buttons of the encoders take the rows of STF and Enter, so that
// the left knob is Enter (left mouse button in mouse mode) and the right knob
// the STF row (right mouse button in mouse mode).  The panel resets with a
// long press of Fn (see REMOTE_RESET_ROW above).
// For an encoder, its A pin is stored in the first and its B pin in the second
// direction row. All four encoder pins are interrupt pins on the Leonardo,
// which the Encoder library needs for reliable counting.
// Order: btnFn, btnMenu, btnX, btnSTF, btnEnter, joyUp, joyDown, joyLeft,
//        joyRight, btnPTT (0xFF = not connected)
const PROGMEM uint8_t default_pin_config[btnSize] = {
    14, 16, 15, 8, 9, 3, 2, 1, 0, 0xFF
};

// --- Layouts of the panel --------------------------------------------------
// The layouts are generated from the table SteFly-Remote-Layouts.xlsx of
// SteFlyRemoteCore (extras/layouts) by extras/tools/layouts-from-xlsx.py:
// layouts/layouts.h holds the key maps and the table all_layouts[] that the
// panel reports to the host, LAYOUTS.md their description.  Index 0 is the
// factory default.
#include "layouts/layouts.h"

// Encoder counts per step. The former rotary sketch divided the encoder
// position by 2, which is kept here so that the panel feels the same.
const long encoder_counts_per_step = 2;
// Mouse mode works on single encoder counts instead of steps, so that the
// cursor can be placed precisely. The distance of one count is set by the
// MouseStep setting, in quarters of the layout's mouse distance (JoyMouse of
// a direction row). Turning faster can multiply it, up to the
// mouse acceleration, which is fixed at 1 for now (see RemoteSettings.h):
//   time since the previous count of this encoder >= slow  -> x1
//                                                  >= fast -> x accel/2
//                                                  <  fast -> x accel
const unsigned long encoder_mouse_slow_ms = 30;
const unsigned long encoder_mouse_fast_ms = 10;
// Upper limit of keyboard steps handled in one loop pass. Fast turning is not lost,
// the rest is sent in the following passes, but the loop keeps serving the
// buttons, the watchdog and the serial port in between.
const uint8_t encoder_max_steps_per_pass = 4;
// Counts of the first step of a knob that is turned while it is pressed.
// Pressing a knob easily moves it by a count or two, which must not send
// the key of a pressed turn and swallow the click; the value is a first
// guess, to be checked on the panel.
const long encoder_pressed_counts = 2 * encoder_counts_per_step;

struct EncoderChannel {
  uint8_t rowPlus;    // row holding pin A (with Knobs 0 the row of a rising count)
  uint8_t rowMinus;   // row holding pin B (with Knobs 0 the row of a falling count)
  uint8_t rowPush;    // push button of this encoder
};
const EncoderChannel encoder_channel[] = {
  { encLeftCCW,  encLeftCW,   btnEnter },  // left knob
  { encRightCW,  encRightCCW, btnSTF   },  // right knob
};
const uint8_t encoder_count = sizeof(encoder_channel) / sizeof(encoder_channel[0]);

// The row whose keys a knob turn sends.  The layout gives the vertical
// knob the rows of the left knob (encLeftCW = down, encLeftCCW = up) and
// the horizontal one those of the right knob (encRightCW = right,
// encRightCCW = left).  The setting Knobs (RemoteSettings.h) only chooses
// which knob is the vertical one and which way each turns, for every
// layout; the keys, the mouse distances and the keys of a pressed turn of
// those rows stay as the layout has them:
//   +1  the knobs swapped: the right knob moves up and down
//   +2  the up/down knob reversed: clockwise up
//   +4  the left/right knob reversed: clockwise left
// A rising count is anticlockwise on the left knob and clockwise on the
// right one (measured on the panel).
uint8_t keyRow(uint8_t c, bool up) {
  const uint8_t k = settings.knob_turn;
  bool clockwise = (c == 0) ? !up : up;
  bool vertical = (c == ((k & 1) ? 1 : 0));
  if (vertical) {
    if (k & 2) clockwise = !clockwise;
    return clockwise ? encLeftCW : encLeftCCW;
  }
  if (k & 4) clockwise = !clockwise;
  return clockwise ? encRightCW : encRightCCW;
}

// The encoders are constructed in remoteDeviceSetup(), after the pin
// configuration has been read from the EEPROM, in the same way as the push
// buttons of the core. An encoder whose pins are not configured stays unused.
alignas(Encoder) static uint8_t encoder_storage[encoder_count * sizeof(Encoder)];
Encoder* const encoder = reinterpret_cast<Encoder*>(encoder_storage);
bool encoder_used[encoder_count];
long encoder_position[encoder_count];   // position already turned into steps
unsigned long encoder_mouse_time[encoder_count];  // time of the last mouse count
bool encoder_held[encoder_count];          // knob pressed in the last pass
bool encoder_pressed_turn[encoder_count];  // knob turned while pressed
bool encoder_synced = false;

// ----------------------------------------------------------------------------
void setup() {
  coreSetup();
}

// ----------------------------------------------------------------------------
void loop() {
  coreLoop();
}

// ----------------------------------------------------------------------------
// Called by coreSetup() after the push buttons are bound to their pins.
void remoteDeviceSetup() {
  for (uint8_t c = 0; c < encoder_count; c++) {
    uint8_t pinA = active_pin_config[encoder_channel[c].rowPlus];
    uint8_t pinB = active_pin_config[encoder_channel[c].rowMinus];
    encoder_used[c] = (pinA != 0xFF) && (pinB != 0xFF);
    if (encoder_used[c])
      new (&encoder[c]) Encoder(pinA, pinB);
  }
}

// ----------------------------------------------------------------------------
// One step of an encoder in keyboard mode: the row's key, the same meaning a
// direction row has on the Remote Stick.
void encoderKeyStep(uint8_t row) {
  if (btn_design[row].JoyKey.key)
    sendKey(btn_design[row].JoyKey);
}

// ----------------------------------------------------------------------------
// Turns all pending counts of encoder c into one mouse move. The direction
// row is selected by the sign of the counts, the distance per count by the
// layout and by how fast the knob is turned.
void encoderMouseMove(uint8_t c, long counts) {
  uint8_t row = keyRow(c, counts > 0);
  long n = counts > 0 ? counts : -counts;
  unsigned long dt = time_now - encoder_mouse_time[c];
  encoder_mouse_time[c] = time_now;
  int accel = settings.mouse_accel;
  int factor = (dt >= encoder_mouse_slow_ms) ? 1 :
               (dt >= encoder_mouse_fast_ms) ? max(1, accel / 2) : accel;
  Mouse.move(remoteMouseDistance(btn_design[row].JoyMouse.ext, n, factor),
             remoteMouseDistance(btn_design[row].JoyMouse.key, n, factor));
}

// ----------------------------------------------------------------------------
// Mouse move of a knob turned while pressed, with MOUSE-UP etc. in the
// layout: the direction comes from that code, the distance per count from
// the row's mouse distance (the layout's mouse step), like in mouse mode.
void encoderPressedMouse(uint8_t c, long counts) {
  uint8_t row = keyRow(c, counts > 0);
  long n = counts > 0 ? counts : -counts;
  const sKey &m = btn_design[row].JoyMouse;
  int8_t step = max(abs((int8_t)m.ext), abs((int8_t)m.key));
  if (step == 0)
    step = 4;
  int8_t dx = 0, dy = 0;
  switch (btn_design[row].JoyPressed.key) {
    case MOUSE_MOVE_UP:    dy = -step; break;
    case MOUSE_MOVE_DOWN:  dy =  step; break;
    case MOUSE_MOVE_LEFT:  dx = -step; break;
    case MOUSE_MOVE_RIGHT: dx =  step; break;
  }
  Mouse.move(remoteMouseDistance((uint8_t)dx, n, 1),
             remoteMouseDistance((uint8_t)dy, n, 1));
}

// ----------------------------------------------------------------------------
// Called by coreLoop() in every pass once the start delay has elapsed.
void remoteDeviceUpdate() {
  for (uint8_t c = 0; c < encoder_count; c++) {
    if (!encoder_used[c])
      continue;
    const EncoderChannel &ch = encoder_channel[c];
    long position = encoder[c].read();
    // Turns made during the start delay are dropped instead of being sent
    // as a burst of keys once the panel becomes active.
    if (!encoder_synced) {
      encoder_position[c] = position;
      continue;
    }
    // While the knob is pressed, a full step sends the layout's key for a
    // pressed turn (e.g. SHIFT+UP) and uses up the press, so that it sends
    // no click on its release.  Without such a key, and in mouse mode, the
    // turns are dropped: pressing a knob easily moves it by a count or two,
    // which must not end up as an arrow key next to the Enter or STF
    // action - the same reason why the stick ignores the joystick
    // directions while Enter is pressed.
    // The first pressed step needs encoder_pressed_counts, so that the
    // counts a press itself causes do not yet count as a turn.
    // A mouse move as the key of a pressed turn (MOUSE-UP etc.) moves the
    // mouse instead and starts the mouse mode of a pressed turn, which
    // lasts until a knob is turned without being pressed (see RemoteCore.h).
    if (button[ch.rowPush].isPressed()) {
      if (!encoder_held[c]) {
        encoder_held[c] = true;
        encoder_pressed_turn[c] = false;
      }
      long diff = position - encoder_position[c];
      long need = encoder_pressed_turn[c] ? encoder_counts_per_step : encoder_pressed_counts;
      uint8_t row = keyRow(c, diff > 0);
      if (diff != 0 && isMouseMove(btn_design[row].JoyPressed)) {
        // A mouse move: the first step starts the mouse mode of a pressed
        // turn (and uses up the press), then every count moves the mouse.
        if (!encoder_pressed_turn[c]) {
          if (diff < need && diff > -need)
            continue;
          encoder_pressed_turn[c] = true;
          sendPressedTurn(row, ch.rowPush);
        }
        encoder_position[c] = position;
        encoderPressedMouse(c, diff);
      } else if (mouse_active) {
        encoder_position[c] = position;
      } else if (diff >= need || diff <= -need) {
        encoder_position[c] += diff > 0 ? need : -need;
        encoder_pressed_turn[c] = true;
        if (!sendPressedTurn(row, ch.rowPush))
          encoder_position[c] = position;   // no key: drop the turn
      }
      continue;
    }
    if (encoder_held[c]) {
      // just released: drop what the press left over, a part of a step
      // or the counts of a press without a pressed turn
      encoder_held[c] = false;
      encoder_position[c] = position;
      continue;
    }
    if (mouse_auto) {
      // The first turn of a knob that is not pressed ends the mouse mode of
      // a pressed turn.  It sends nothing, so that the turn that ends the
      // mode does not also move the focus; the next step is an arrow key.
      long diff = position - encoder_position[c];
      if (diff >= encoder_counts_per_step || diff <= -encoder_counts_per_step) {
        encoder_position[c] = position;
        leaveAutoMouse();
      }
      continue;
    }
    if (mouse_active) {
      long diff = position - encoder_position[c];
      if (diff != 0) {
        encoder_position[c] = position;
        encoderMouseMove(c, diff);
      }
      continue;
    }
    for (uint8_t steps = 0; steps < encoder_max_steps_per_pass; steps++) {
      long diff = position - encoder_position[c];
      if (diff >= encoder_counts_per_step) {
        encoder_position[c] += encoder_counts_per_step;
        encoderKeyStep(keyRow(c, true));
      } else if (diff <= -encoder_counts_per_step) {
        encoder_position[c] -= encoder_counts_per_step;
        encoderKeyStep(keyRow(c, false));
      } else {
        break;
      }
    }
  }
  encoder_synced = true;
}
