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

The layouts in `layouts/` belong to the panel. They started as copies of the
Remote Stick layouts of the same name and can be tuned independently, e.g.
when the panel is used next to a stick that already covers some functions.
Only the basic layout (index 0) comes from the library and is the same on
both devices.

## Controls

The layout rows are those of the Remote Stick:

| Row | Control                     | Basic layout                        |
|-----|-----------------------------|-------------------------------------|
| 0   | Fn button (pin 14)          | toggle mouse / keyboard mode        |
| 1   | M button (pin 16)           | F1 (QuickMenu), long: M (audio menu)|
| 2   | X button (pin 15)           | ESC, long: X (quit / shutdown)      |
| 3   | right knob push (pin 8)     | toggle STF / Vario                  |
| 4   | left knob push (pin 9)      | Enter (mouse click in mouse mode), long (2 s): reset |
| 5/6 | left encoder (pins 3/2)     | Up / Down                           |
| 7/8 | right encoder (pins 1/0)    | Left / Right                        |

In mouse mode the encoders move the cursor vertically (left) and horizontally
(right). Every encoder count moves it by a quarter of the layout's mouse
distance (1 pixel with the shipped layouts), however fast the knob is
turned; the acceleration of earlier builds is switched off since v4.2. The
mouse step, the double click window and the long press time can be changed
from OpenSoar's device manage dialog (settings MouseStep, DblClick,
LongPress).

All rows can be changed with the layout commands of the core, e.g.
`$PSRCS,S,Layout,N` or `$PSRCK,S,Key,btn,slot,ext,key`; for the encoder rows
5..8, slot 0 is the key of one encoder step and slots 1 and 2 hold the X and
Y distance of a mouse step. Turns of a knob are ignored while it is pressed.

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
