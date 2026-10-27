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
#include <SteFlyRemoteCore.h>

const char* Device  = "Rotary Panel (SteFly)";
const char* Date    = __DATE__;
const char* Version = "v3.0";

// check Linux delimiter and/or Window delimiter:
const char* FileName  = (strrchr(__FILE__, '/') ?                     \
            strrchr(__FILE__, '/') + 1 : (strrchr(__FILE__, '\\') ?   \
            strrchr(__FILE__, '\\') + 1 : __FILE__));

// Written to a blank EEPROM on the first start.
const char DefaultSerialNumber[] = "SF-SRP:00001";  // SteFly Rotary Panel

// The direction rows of the shared layouts, named after the encoder that
// drives them. Turning an encoder so that its count rises selects the first
// row of the pair, which matches the directions of the former rotary sketch:
// left encoder up/down, right encoder left/right.
enum {
       encLeftUp    = joyUp,    encLeftDown   = joyDown,
       encRightLeft = joyLeft,  encRightRight = joyRight
};

// Factory wiring of the panel, see RemoteEEprom.h (pin config block).
// The push buttons of the encoders take the rows of STF and Enter, so that
// the left knob is Enter (long press resets the panel, mouse click in mouse
// mode) and the right knob toggles STF/Vario like the STF button of the stick.
// For an encoder, its A pin is stored in the first and its B pin in the second
// direction row. All four encoder pins are interrupt pins on the Leonardo,
// which the Encoder library needs for reliable counting.
// Order: btnFn, btnMenu, btnX, btnSTF, btnEnter, joyUp, joyDown, joyLeft,
//        joyRight, btnPTT (0xFF = not connected)
const PROGMEM uint8_t default_pin_config[btnSize] = {
    14, 16, 15, 8, 9, 3, 2, 1, 0, 0xFF
};

// --- Layouts of the panel --------------------------------------------------
// The basic layout comes from the library and is the same on all SteFly
// devices. The others belong to the panel: they started as copies of the
// Remote Stick layouts of the same name and may be tuned independently, e.g.
// when the panel is used next to a stick that already covers some functions.
// The index is what $PSRCS,S,Layout,N selects and what the EEPROM stores, so
// layout_basic stays first and new layouts are appended.
#include "layouts/advanced-layout.h"
#include "layouts/android-layout.h"
#include "layouts/android2-layout.h"
#include "layouts/starterkey-layout.h"
#include "layouts/starterkey2-layout.h"
#include "layouts/test-layout.h"

const PROGMEM void* const all_layouts[] = {
    layout_basic,      // from SteFlyRemoteCore, same on all devices
    layout_advanced,   // w/ some dbl clicks and slow click behavior
    layout_android,    // w/o dbl click
    layout_android2,   // w/ dbl click
    layout_starterkey, // w/o dbl click
    layout_starterkey2,// w/ dbl click
    layout_test,       // test layout
};
const uint8_t NUM_LAYOUTS = sizeof(all_layouts) / sizeof(all_layouts[0]);

// Encoder counts per step. The former rotary sketch divided the encoder
// position by 2, which is kept here so that the panel feels the same.
const long encoder_counts_per_step = 2;
// Mouse mode works on single encoder counts instead of steps, so that the
// cursor can be placed precisely. A layout's mouse distance (LongClick/
// DblClick of a direction row, 4 pixels in the shipped layouts) is made for
// one joystick repeat of the stick; one encoder count moves the cursor by a
// quarter of it while the knob is turned slowly, i.e. 1 pixel. Turning
// faster multiplies the distance, so that the cursor still crosses the
// screen in reasonable time:
//   time since the previous count of this encoder >= slow  -> x1
//                                                  >= fast -> x2
//                                                  <  fast -> x4
const int encoder_mouse_divisor = 4;
const unsigned long encoder_mouse_slow_ms = 30;
const unsigned long encoder_mouse_fast_ms = 10;
// Upper limit of keyboard steps handled in one loop pass. Fast turning is not lost,
// the rest is sent in the following passes, but the loop keeps serving the
// buttons, the watchdog and the serial port in between.
const uint8_t encoder_max_steps_per_pass = 4;

struct EncoderChannel {
  uint8_t rowPlus;    // row selected while the count rises (holds pin A)
  uint8_t rowMinus;   // row selected while the count falls (holds pin B)
  uint8_t rowPush;    // push button of this encoder
};
const EncoderChannel encoder_channel[] = {
  { encLeftUp,    encLeftDown,   btnEnter },  // left encoder
  { encRightLeft, encRightRight, btnSTF   },  // right encoder
};
const uint8_t encoder_count = sizeof(encoder_channel) / sizeof(encoder_channel[0]);

// The encoders are constructed in remoteDeviceSetup(), after the pin
// configuration has been read from the EEPROM, in the same way as the push
// buttons of the core. An encoder whose pins are not configured stays unused.
alignas(Encoder) static uint8_t encoder_storage[encoder_count * sizeof(Encoder)];
Encoder* const encoder = reinterpret_cast<Encoder*>(encoder_storage);
bool encoder_used[encoder_count];
long encoder_position[encoder_count];   // position already turned into steps
unsigned long encoder_mouse_time[encoder_count];  // time of the last mouse count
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
// Mouse distance of 'counts' encoder counts along one axis of a row, with
// 'factor' as the speed multiplier. A non-zero layout distance never ends up
// as no movement at all, even for very small values.
int encoderMouseDistance(uint8_t layout_value, long counts, int factor) {
  int per_count = (int8_t)layout_value;
  if (per_count == 0)
    return 0;
  long d = (long)per_count * counts * factor / encoder_mouse_divisor;
  if (d == 0)
    d = (per_count > 0) ? 1 : -1;
  return constrain(d, -127, 127);
}

// ----------------------------------------------------------------------------
// Turns all pending counts of encoder c into one mouse move. The direction
// row is selected by the sign of the counts, the distance per count by the
// layout and by how fast the knob is turned.
void encoderMouseMove(uint8_t c, long counts) {
  const EncoderChannel &ch = encoder_channel[c];
  uint8_t row = counts > 0 ? ch.rowPlus : ch.rowMinus;
  long n = counts > 0 ? counts : -counts;
  unsigned long dt = time_now - encoder_mouse_time[c];
  encoder_mouse_time[c] = time_now;
  int factor = (dt >= encoder_mouse_slow_ms) ? 1 :
               (dt >= encoder_mouse_fast_ms) ? 2 : 4;
  Mouse.move(encoderMouseDistance(btn_design[row].JoyX.key, n, factor),
             encoderMouseDistance(btn_design[row].JoyY.key, n, factor));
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
    // While the knob is pressed, its turns are dropped as well: pressing a
    // knob easily moves it by a count or two, which must not end up as an
    // arrow key next to the Enter or STF action - the same reason why the
    // stick ignores the joystick directions while Enter is pressed.
    if (!encoder_synced || button[ch.rowPush].isPressed()) {
      encoder_position[c] = position;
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
        encoderKeyStep(ch.rowPlus);
      } else if (diff <= -encoder_counts_per_step) {
        encoder_position[c] -= encoder_counts_per_step;
        encoderKeyStep(ch.rowMinus);
      } else {
        break;
      }
    }
  }
  encoder_synced = true;
}
