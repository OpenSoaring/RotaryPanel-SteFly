/* ----------------------------------------------------------------------------
Rotary panel for OpenSoar/XCSoar, emulates a keyboard and mouse
hardware is just 3 pushbuttons connected between pins of an Arduino Leonardo
and GND and a joy stick button for arrow keys or mouse action and Enter

Button layout Stefly Rotary Panel (3 button type with 2 rotary encoder) as shown on 
https://www.stefly.aero/product-category/stick_input_unit/rotary_modules (left hand side)

the code is started wit the OpenVario script 'Stick_Remote_Control_20170429.ino'
available at http://ftp.openvario.org/Stick_Remote_Control_20170429.ino (see:
https://www.openvario.org/doku.php?id=projects:remote_00:top)

... and is very similar to the StickRemoteControl-SteFly.ino

the sketch uses libraries from
* https://github.com/thomasfredericks/Bounce2  - part of PushButton
* https://github.com/r89m/Button               - part of PushButton
* https://github.com/r89m/PushButton 
// The rotary encoder library: 
* http://www.pjrc.com/teensy/td_libs_Encoder.html
-----------------------------------------------------------------------------*/
// possible version types: VERSION_OLD (= v1.0), VERSION_NEW (= v2.0) or VERSION_EXT (= v2.1)
#define VERSION_OLD 0  // equivalent to the previous version 'Stick_Remote_Control_br'
                       // the differce is the use of Arduino IDE 2, and other libraries
                       // and a complete different code flow, so I expect a better 
                       // debounce behavior of the keys here
                       // Version: v1.0
#define VERSION_NEW 1  // previous version with added watchdog only and 
                       // (WatchDog-)Reset at long pressed Enter button (joy
                       // stick button) and with diagonal movement of the mouse
                       // and the activation of the serial interface
                       // Version: v2.0
#define VERSION_EXT 2  // extended version with WatchDog and additional key 'Q' (= quit)
                       // on long pressed X button (> 1sec,  < 4sec), 'X' (= shutdown) on very
                       // long pressed X button (> 4sec), 'E' (= btn_design) on long pressed.
                       // (> 1sec) Fn button
                       // Mouse moves at an increased speed after ~0.8 sec
                       // Version: v2.1
#define VERSION_EXT2 3  // extended version with shift key 
                       // Version: v3.0
// -----------------------------------------------------------
#define VERSION_TYPE    VERSION_NEW  // OLD, NEW or EXT
// -----------------------------------------------------------
#include <Mouse.h>
#include <Keyboard.h>
#include <PushButton.h>
#include <Encoder.h>

#if VERSION_TYPE >= VERSION_NEW
# include "avr/wdt.h"
# define WITH_WATCHDOG
# define WITH_SERIAL
#endif

#if VERSION_TYPE >= VERSION_EXT
# define MOUSE_ACCELERATOR
#endif

const char* Device  = "Stick Remote Control (SteFly)";
const char* Date    = __DATE__;  // = Compile Date: "2025-01-24";
#if VERSION_TYPE  == VERSION_OLD
  const char* Version = "v1.0";
#elif VERSION_TYPE  == VERSION_NEW
  const char* Version = "v2.0";
#elif VERSION_TYPE  == VERSION_EXT
  const char* Version = "v2.1";
#else  // VERSION_TYPE : VERSION_EXT2
  const char* Version = "v3.0";
#endif

// check Linux delimiter and/or Window delimiter: 
const char* FileName  = (strrchr(__FILE__, '/') ?                     \
            strrchr(__FILE__, '/') + 1 : (strrchr(__FILE__, '\\') ?   \
            strrchr(__FILE__, '\\') + 1 : __FILE__));

// define timing for buttons etc.
const int button_hold_threshold = 900;
const int button_long_hold      = 5000;  // = 5 seconds
const int MouseDistance = 10;     // mouse one step (-> mouse speed and accurancy)

// Create instances of PushButtons on digital pins
enum {
       btnLeft, btnRight,
       btnFn, btnMenu, btnX, 
       btnSize
};
// --------------------------------------------------------------------------------------
int accel = 2;
// This is an acceleration factor. Use between 1 and 8 to suit how quickly the volume goes up or down.

Encoder myEnc[2] = { {3, 2}, {1, 0}};
// These are the pins to which the rotary encoder 1 and 2 is connected.
// Pins 0-3 are the interrupt pins on a Leonardo/Uno, which give best performance with a rotary encoder.
// Use other pins if you wish, but performance may suffer.
long Position[2]  = { -999, -999 };

// --------------------------------------------------------------------------------------

// define variables
boolean mouse_active = false;
int first_pressed = 0;
int joy_active = 0;
int key_bounce = 0;
int joy_counter[]         = {0,0,0,0,0};
int repeat_mode[]         = {0,0,0,0,0};
unsigned long btn_timer[] = {0,0,0,0,0};
int x_repeat = 0;

unsigned long timeNow = 0;
#ifdef  WITH_WATCHDOG
unsigned long timeWDT = 0;
#endif
enum {LEFT, RIGHT};
enum {PIN, KEY_PRESSED, KEY_LONG, KEY_VERYLONG, KEY_SHIFT};

/* -----------------------------------------------------------------
 define press (short press) and hold (long press) functions for each button
 settings in XCSoar default.xci are
 F1 QuickMenu
 F2 Analysis
 F3 Checklist
 F4 FlarmTraffic
 F5 GotoLookup (Select Waypoint)
 F6 Setup Alternates
 F7 Setup Task
 F8 Setup Basic (wingload,bugs, QNH)
 F9
    Status all
    Calculator (tasks)

 settings in openvario.xci
 V for vario mode
 S for speed to fly mode
 M for vario menu (audio)
 Q for quit
 X for shutdown
 E for btn_design (Pilot Event or something else)
------------------------------------------------------------------*/
const int btn_design[btnSize][5] = {
   // Pin,short pressed    >= 1 Second  very long
//  PIN, PRESSED,      LONG,    VERYLONG, SHIFT     // KEY_ field
    { 9, KEY_RETURN,      0,           0,   0  },   // btnLeft: joystick button
    { 8, KEY_RETURN,      0,           0,   0  },   // btnRight - not connected here
#if VERSION_TYPE  >=  VERSION_EXT
    {14, 0,               'e',         0,   'E'},   // btnFn: mouse switch (and 'P')
    {16, KEY_F1,          'm',         0,   'M'},   // btnMenu: QuickMenu and AudioMenue
    {15, KEY_ESC,         'q',         'X', 'Q'},   // btnX: ESC and 'Q'uit, or Shutdown
#elif VERSION_TYPE  <=  VERSION_NEW
    {14, 'M',             0,           0,   0  },   // btnFn: Audio/Vario Menu
    {16, KEY_F1,          0,           0,   0  },   // btnMenu: QuickMenu and AudioMenue
    {15, KEY_ESC,         0,           0,   0  }    // btnX: ESC and 'Q'uit, or Shutdown
#else
    {14, 0,               0,           0,   0  },   // btnFn: mouse switch (and 'P')
    {16, KEY_F1,          'M',         0,   0  },   // btnMenu: QuickMenu and AudioMenue
    {15, KEY_ESC,         0,           0,   0  }    // btnX: ESC and 'Q'uit, or Shutdown
#endif
};

char STF_key = 'V'; 

const uint8_t pullup = ENABLE_INTERNAL_PULLUP;
PushButton button[btnSize] = {
    {btn_design[btnLeft] [PIN], pullup}, // joystick button
    {btn_design[btnRight][PIN], pullup}, // PTT -> not connected
    {btn_design[btnFn]   [PIN], pullup}, // mouse switch (and 'P')
    {btn_design[btnMenu] [PIN], pullup}, // QuickMenu and AudioMenue
    {btn_design[btnX]    [PIN], pullup}  // ESC and 'Q'uit
};

#ifdef  WITH_WATCHDOG
void watchdogInit() {                                         
        timeWDT = timeNow = millis();
        wdt_reset();
        WDTCSR |= (1 << WDCE) | (1 << WDE);  // set relevant bits to enter watchdog timer configuration mode
        WDTCSR = (1<< WDE) | WDTO_2S;        // turn on WatchDog timer
}
void wdtReset() {
    timeNow = millis();
    if (timeNow - timeWDT >= 450) {  // 2 in 1 second
        timeWDT = timeNow;
        wdt_reset();
    }
}
#endif  // WITH_WATCHDOG

void setup() {
#ifdef WITH_SERIAL
  Serial.begin(9600);
#endif  // WITH_SERIAL
#ifdef  WITH_WATCHDOG
  watchdogInit();
#endif  
  // btnLeft:
  button[btnLeft].onRelease(0,button_hold_threshold-1,onEnter);
  button[btnLeft].onRelease(button_hold_threshold,onReset); // Reset only on left button

  button[btnRight].onRelease(0,button_hold_threshold-1,onEnter);
  button[btnRight].onRelease(button_hold_threshold,onSTF_switch);  // onReset); // STF/Vario switch

  // btnFn
#if VERSION_TYPE  >=  VERSION_EXT
  button[btnFn].onRelease(0,button_hold_threshold-1, onMouseMode);
  button[btnFn].onHold(button_hold_threshold, onButtonLong);
#elif VERSION_TYPE <=  VERSION_NEW
  button[btnFn].onRelease(onButtonReleased);
#else
  button[btnFn].onRelease(onMouseMode);
#endif

  // btnMenu
  button[btnMenu].onRelease(0,button_hold_threshold-1,onButtonReleased);
  button[btnMenu].onHold(button_hold_threshold, onButtonLong);

  // btnX with Short, Long and VeryLong press
#if VERSION_TYPE  >=  VERSION_EXT
  button[btnX].onHoldRepeat(80, 10, onXRepeat);
#endif
  button[btnX].onRelease(onXRelease);

  Keyboard.begin();
  Mouse.begin();
}

void loop() {
  for (int i=0;i<btnSize;i++)
    button[i].update();
  // ----------------------------------------------------------------------
  for (int i=0;i<2;i++)
     EncoderHandler(i);
 
#if VERSION_TYPE > VERSION_OLD
  wdtReset();
#endif
#ifdef WITH_SERIAL
  switch (char c = Serial.read()) {  // one char allowed only
    case 'v': Serial.println(Version);break;
    case 'd': Serial.println(Device);break;
    case 'u': Serial.println(Date);break;
    case 'f': Serial.println(FileName);break;
    default: if (isprint(c)) Serial.println(c);
          break;
  } 
#endif  // WITH_SERIAL
}
// ----------------------------------------------------------------------
void EncoderHandler(int index) {
  long newPosition = myEnc[index].read() / accel;
  long diff = (newPosition - Position[index]);
  if (diff != 0) {

    if (mouse_active) {
        if (index == LEFT)  // Left
            Mouse.move(0, -diff*MouseDistance);
        else             // Right
            Mouse.move(-diff*MouseDistance, 0);
    } else if (diff > 0) {
      Keyboard.write(index == LEFT ? KEY_UP_ARROW : KEY_LEFT_ARROW); 
    } else {
      Keyboard.write(index == LEFT ? KEY_DOWN_ARROW: KEY_RIGHT_ARROW);  
    }
    Position[index] = newPosition;
  }
}
// ----------------------------------------------------------------------

void onBtnPress(PushButton& btn) {
  int index = &btn - button;
  btn_timer[index] = millis();
}
void onEnter(PushButton& btn){
    if (mouse_active) 
      Mouse.click(MOUSE_LEFT);
    else {
      if (btn_design[0][KEY_PRESSED]) {
        Keyboard.write(btn_design[0][KEY_PRESSED]);
      }
    }
}

void onMouseMode(PushButton& btn){
    mouse_active = !mouse_active;
}
void onButtonReleased(PushButton& btn){
  int index = &btn - button;

  if (btn_design[index][KEY_PRESSED]) {
    Keyboard.write(btn_design[index][KEY_PRESSED]);
  }
}

void onReset(PushButton& btn){
  if (btn_design[0][KEY_LONG]) {
    Keyboard.write(btn_design[0][KEY_LONG]);
  }
  exit(1);
} 

void onBtnHeldTopLeft(PushButton& btn){
  int index = &btn - button;
  Keyboard.write(btn_design[index][KEY_LONG]);
}

void onButtonLong(PushButton& btn){
  int index = &btn - button;
  if (btn_design[index][KEY_LONG]) {
    Keyboard.write(btn_design[index][KEY_LONG]);
  }
}
 
void onButtonVeryLong(PushButton& btn){
  int index = &btn - button;
  if (btn_design[index][KEY_VERYLONG]) {
    Keyboard.write(btn_design[index][KEY_VERYLONG]);
  } else if (btn_design[index][KEY_LONG]) {
    Keyboard.write(btn_design[index][KEY_LONG]);
  }
} 

#if VERSION_TYPE  >=  VERSION_EXT
void onXRepeat(PushButton& btn){
  
  if (!x_repeat++)
      btn_timer[btnX] = millis();
}
#endif  // VERSION_TYPE  >=  VERSION_EXT

void onXRelease(PushButton& btn) {
#if  VERSION_TYPE  >=  VERSION_EXT
  unsigned long release_time = millis() - btn_timer[btnX];
  char key = 0;
  if (x_repeat < 3 ) 
      key = 0;
  if (x_repeat < 100)  // ca. 1sec
      key = btn_design[btnX][KEY_PRESSED];
  else if (x_repeat < 400)   // ca. 4sec
     key = btn_design[btnX][KEY_LONG]; 
  else // x_repeat >= 200)
     key = btn_design[btnX][KEY_VERYLONG]; 
#else
  char key = btn_design[btnX][KEY_PRESSED];
#endif
  if (key) {
    Keyboard.write(key); 
  }
  x_repeat = 0;
}

void onSTF_switch(PushButton& btn){
  // use a BUTTON to switch between Vario or Speed To Fly mode
  STF_key = (STF_key == 'V') ? 'S' : 'V';  // Toggling
  Keyboard.write(STF_key);
}
