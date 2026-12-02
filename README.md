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

How to operate, connect, set up and update the panel is described for
users in **[doc/UserGuide.md](doc/UserGuide.md)** (Deutsch:
**[doc/Benutzerhandbuch.md](doc/Benutzerhandbuch.md)**).

The layouts Android1 and Android2 (from v4.4.1) are Standard with the three
Android functions on Fn, M and X: hide the app (home screen), switch to the
previous app, and the power menu for switching off and restarting.
Android1 puts them on the clicks, so that w, F1 and ESC are missing there;
Android2 puts them on the double clicks instead of b, d and f. The power
menu needs a device whose power button opens that menu on a long press, see
"Extended keys" in the README of SteFlyRemoteCore.

## Controls

The layout rows are those of the Remote Stick:

| Row | Control                                   | Layout Basic1.2                 |
|-----|-------------------------------------------|---------------------------------|
| 0   | Fn button (pin 14)                        | w, long (2 s): reset            |
| 1   | M button (pin 16)                         | F1 (QuickMenu)                  |
| 2   | X button (pin 15)                         | ESC, long: x (quit / shutdown)  |
| 3   | right knob push (pin 8)                   | Enter, long: t (STF / Vario), right mouse button in mouse mode |
| 4   | left knob push (pin 9)                    | Enter, left mouse button in mouse mode |

**Reset:** the panel restarts after Fn is held for 2 s, in every layout.
Up to v4.3 it was the left knob, like the joystick push of the Remote
Stick; but the knobs are held down to be turned (pressed turn, mouse by
pressed turns), and a reset there could cut that short. The Remote Stick
keeps its reset on the joystick push, where it has been for years and
because not every stick has an Fn button. Held for 5 s, Fn restarts the
panel even if its program hangs (emergency reset).

**Long press of a knob:** its long key is sent when the knob is released
after the long press time, and only if it was not turned meanwhile, so
that holding a knob before turning it never sends its long key. The
buttons Fn, M and X send their long key as soon as the time has passed.
| 5/6 | right knob, clockwise / anticlockwise (pins 3/2) | Right / Left             |
| 7/8 | left knob, anticlockwise / clockwise (pins 1/0)  | Up / Down                |

All layouts turn the knobs the same way: the left knob moves up and down,
clockwise down, the right knob left and right, clockwise right. Why, what
earlier panels did and how to change it for yourself: see "Turning
direction of the knobs" below.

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
is pressed. A pressed turn uses up the press (no click, no long key); without
a key for it the turns of a pressed knob are ignored. With a mouse move
(MOUSE-UP etc., layout Special) a pressed turn moves the mouse and keeps the
panel in mouse mode until a knob is turned without being pressed or Fn, M
or X is pressed; see LAYOUTS.md. In any mouse mode the left knob is the
left and the right knob the right mouse button.

## Turning direction of the knobs

There is no standard for which knob of a panel like this moves up and down
and which one left and right, nor for the direction a turn clockwise
means. The software of the SteFly panels has handled it differently over
the years:

| Panel software                          | Left knob                      | Right knob                      |
|-----------------------------------------|--------------------------------|---------------------------------|
| RotaryModule 1.1 (Stefan Langer)        | left/right, clockwise right    | up/down, clockwise up           |
| RotaryModule 2.0 + mouse (Stefan Langer)| left/right, clockwise right    | up/down, clockwise up           |
| RotaryEncoderButtonXCsoar V4 (Thomas Hanika) | up/down, clockwise down   | left/right, clockwise right     |
| this sketch up to v4.2.x                | left/right, clockwise right    | up/down, clockwise up           |
| this sketch from v4.3.2, all layouts    | up/down, clockwise down        | left/right, clockwise right     |

From v4.3.2 every layout of the panel turns the knobs the same way, like
V4: a turn clockwise always goes forward, to the next field (down) or to a
larger value (right), as on most rotary controls, e.g. the FMS knob of a
Garmin G1000 or the controller of a car. The left knob is the one that
also confirms (Enter), so moving from field to field and confirming lie on
one knob, while the right one changes values and toggles STF.

This choice is not more right than the earlier ones. Whoever has flown
with one of the earlier variants for years will stumble over it in the
same way, and a different setting is not wrong either. The point is that
all layouts of the panel now agree with each other, so that switching the
layout never changes the direction of a knob.

### Changing it for yourself

The usual variants are a setting of the panel, `Knobs`, which applies to
every layout and stays when another layout is chosen. It is the sum of
three switches on top of the factory setting 0 (left knob up/down,
clockwise down; right knob left/right, clockwise right, like V4):

| Add | Effect                                                    |
|-----|-----------------------------------------------------------|
| +1  | the knobs swapped: the right knob moves up and down       |
| +2  | the up/down knob reversed: clockwise up                   |
| +4  | the left/right knob reversed: clockwise left              |

| Knobs | Left knob                   | Right knob                  | Like                          |
|-------|-----------------------------|-----------------------------|-------------------------------|
| 0     | up/down, clockwise down     | left/right, clockwise right | V4, factory setting           |
| 1     | left/right, clockwise right | up/down, clockwise down     | the knobs swapped             |
| 2     | up/down, clockwise up       | left/right, clockwise right | V4 with up/down reversed      |
| 3     | left/right, clockwise right | up/down, clockwise up       | RotaryModule 1.1/2.0, v4.2.x  |

The values 4 to 7 also reverse the left/right knob; together with the
other switches they make up for a panel whose encoder lines are connected
the other way round, too (the end-of-line test corrects such a board in
its pin configuration instead, see below).

The setting only decides which knob turn sends which of the layout's turn
keys; the keys themselves, the mouse directions and the keys of a pressed
turn (e.g. SHIFT+arrow, MOUSE-DOWN in Special) come from the layout as
before, and the push buttons, the reset and the mouse buttons stay where
they are. It is meant for OpenSoar's device manage dialog, next to
DblClick, LongPress and MouseStep (planned); until then it is set over the
serial port of the panel, e.g. from the serial monitor of the Arduino IDE
(9600 baud, line ending "Newline"; the NMEA checksum may be left out):

```
$PSRCS,S,Knobs,1
```

and read back in the settings block (`$PSRCI,R,Settings`). It needs
firmware v4.3.4 or later.

For any other behaviour, e.g. only one knob reversed, every key of the
active layout can be changed on the panel itself with

```
$PSRCK,S,Key,<row>,<slot>,<ext>,<key>
```

over the same serial port; the change stays in the EEPROM. All values are
decimal. For the knob rows (see the table under Controls)
slot 0 is the key of a turn, slot 1 the mouse step (ext = X, key = Y, a
negative value as 256 minus the amount, e.g. 252 for -4) and slot 2 the key
of a turn while pressed (ext 32 = SHIFT). Arrow keys: up 218, down 217,
left 216, right 215.

The rows are those of the setting Knobs 0 (see the table under Controls).
As an example, the turning of RotaryModule 1.1 and 2.0 (the same as
Knobs 3) written into the layout itself takes these twelve commands:

```
$PSRCK,S,Key,5,0,0,218     right knob clockwise: up
$PSRCK,S,Key,5,1,0,252       mouse up
$PSRCK,S,Key,5,2,32,218      pressed: SHIFT+up
$PSRCK,S,Key,6,0,0,217     right knob anticlockwise: down
$PSRCK,S,Key,6,1,0,4         mouse down
$PSRCK,S,Key,6,2,32,217      pressed: SHIFT+down
$PSRCK,S,Key,7,0,0,216     left knob anticlockwise: left
$PSRCK,S,Key,7,1,252,0       mouse left
$PSRCK,S,Key,7,2,32,216      pressed: SHIFT+left
$PSRCK,S,Key,8,0,0,215     left knob clockwise: right
$PSRCK,S,Key,8,1,4,0         mouse right
$PSRCK,S,Key,8,2,32,215      pressed: SHIFT+right
```

(only the command, without the comment; with Knobs 0). Only reversing the
left knob (clockwise up) needs the rows 7 and 8 with up and down swapped. A pressed
turn that should send nothing gets `<ext>,<key>` = `0,0`.

A layout changed this way becomes the panel's own layout: the panel keeps
it over restarts and firmware updates and reports it as layout 255.
Selecting a layout from the list again replaces it with that layout of the
table. Layouts with other modifier keys (Alt1, Alt2, Mouse1, Mouse2) keep
their modifier in `<ext>` (ALT 64, CTRL 16, plus 32 for SHIFT).

A panel whose knobs are wired to other pins than the SteFly board is a
different matter: it is corrected once in the pin configuration of the
device by the end-of-line test (`RemoteCore/extras/tools/stefly-eol.py`),
so that every layout fits it again.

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
