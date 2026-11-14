# Rotary Panel (SteFly)

Arduino sketch for the SteFly Rotary Panel, an input device for OpenSoar and
XCSoar with three buttons and two rotary encoders with push buttons:
<https://www.stefly.aero/product-category/stick_input_unit/rotary_modules>

The panel is the same device as the SteFly Remote Stick
(`StickRemote-SteFly` on GitHub), only with rotary encoders instead of the
joystick. Serial protocol, layout framework and EEPROM, watchdog, reset log,
USB recovery and the Click/LongClick/DblClick handling come from the shared
**SteFlyRemoteCore** library, so both devices behave the same and understand
the same `$PSRC...` commands.

The layouts of the panel (`layouts/layouts.h`) and their description
(**[LAYOUTS.md](LAYOUTS.md)**) are generated from the table
`extras/layouts/SteFly-Remote-Layouts.xlsx` of SteFlyRemoteCore by its tool
`extras/tools/layouts-from-xlsx.py`; they are changed in the table, not in
the generated files.

## Controls

The layout rows are those of the Remote Stick:

| Row | Control                                   | Layout Basic1.2                 |
|-----|-------------------------------------------|---------------------------------|
| 0   | Fn button (pin 14)                        | w                               |
| 1   | M button (pin 16)                         | F1 (QuickMenu)                  |
| 2   | X button (pin 15)                         | ESC, long: x (quit / shutdown)  |
| 3   | right knob push (pin 8)                   | Enter, long: t (STF / Vario)    |
| 4   | left knob push (pin 9)                    | Enter (mouse click in mouse mode), long (2 s): reset |
| 5/6 | right knob, clockwise / anticlockwise (pins 3/2) | Right / Left             |
| 7/8 | left knob, anticlockwise / clockwise (pins 1/0)  | Up / Down                |

All layouts turn the knobs like the sketch RotaryEncoderButtonXCsoarV4: the
left knob moves up and down, clockwise down, the right knob left and right,
clockwise right, so that clockwise is always the next field or a larger
value. RotaryModule 1.1 and 2.0 had the left knob horizontal and the right
one vertical, clockwise up; who wants that sets up a layout of his own.

Up to 4.2 the sketch took the encoder on the pins 3/2 for the left knob;
measured on the panel it is the right one, so in 4.2 the left knob sent
Left/Right and the right knob Up/Down, and pressing one knob held back the
turns of the other.

In mouse mode the knobs move the cursor in the direction of their arrow
keys. Every encoder count moves it by a quarter of the layout's mouse
distance (1 pixel with the shipped layouts), however fast the knob is
turned; the acceleration of earlier builds is switched off since v4.2. The
mouse step, the double click window and the long press time can be changed
from OpenSoar's device manage dialog (settings MouseStep, DblClick,
LongPress).

All rows can be changed with the layout commands of the core, e.g.
`$PSRCS,S,Layout,N` or `$PSRCK,S,Key,btn,slot,ext,key`; for the encoder rows
5..8, slot 0 is the key of one encoder step, slot 1 the X (ext) and Y (key)
distance of a mouse step and slot 2 the key of a step turned while the knob
is pressed. A pressed turn uses up the press (no click, no reset); without
a key for it the turns of a pressed knob are ignored. With a mouse move
(MOUSE-UP etc., layout Special) a pressed turn moves the mouse and keeps the
panel in mouse mode until a knob is turned without being pressed or Fn, M
or X is pressed; see LAYOUTS.md. In any mouse mode the left knob is the
left and the right knob the right mouse button.

## Building

Libraries: SteFlyRemoteCore (installed as an Arduino library, e.g. as a
directory junction `Documents\Arduino\libraries\SteFlyRemoteCore` to the
RemoteCore folder), Encoder
(PJRC, 1.4.4), Keyboard, Mouse, Bounce2, r89m Buttons and r89m PushButton.

Board: "SteFly Rotary Panel" (USB 1209:8502, product "Rotary Panel"), defined
in `extras/arduino/boards.local.txt` of SteFlyRemoteCore together with the
stick's board and installed into the AVR core with
`extras/tools/install-boards-local.ps1` of the library.
OpenSoar recognises the panel by this USB id. A build for the plain Arduino
Leonardo works as well, but then the panel reports the Leonardo's id.

Windows: the driver package in `extras/windows-driver/` of SteFlyRemoteCore
covers the panel as well. It only binds the usbser.sys of Windows
to the serial interface and gives it the name "SteFly Rotary Panel" in the
Device Manager; the keyboard and mouse work without it.

Flashing a released firmware from the SteFly workspace, with the stick
allowed to stay plugged in: `flash-panel-<version>.cmd` (e.g.
`flash-panel-4.2.2.cmd`), or
`python RemoteCore\extras\tools\programmer.py --device panel`.
