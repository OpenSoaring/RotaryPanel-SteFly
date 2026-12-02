# SteFly Rotary Panel – User Guide

For firmware 4.4 and later (current: 4.4.1); differences to 4.3 are noted.
Deutsche Fassung: [Benutzerhandbuch.md](Benutzerhandbuch.md)

The SteFly Rotary Panel is a control unit with two rotary knobs and three
buttons for OpenSoar or XCSoar. It is connected by USB to the navigation
device (OpenVario, SteFly NAV, an Android device or a PC) and appears there
as a keyboard and a mouse. It also has a serial interface, through which
OpenSoar recognises and configures it.

The panel is the same device as the SteFly Remote Stick, only with knobs
instead of the joystick. Both can be connected at the same time.

## 1 Controls

| Control | Task in the basic layout |
|---|---|
| Turn left knob | up/down: clockwise down (next field) |
| Push left knob | Enter (confirm) |
| Turn right knob | left/right: clockwise right (larger value) |
| Push right knob | Enter; long: toggle speed to fly / vario |
| Fn | depends on the layout; **hold for 2 s = restart of the panel** |
| M | QuickMenu (F1) |
| X | back/close (ESC); long: quit |

Which action a key triggers in OpenSoar is defined by the program's event
file (.xci). The panel only sends key codes; the tables below give the
effect with OpenSoar's standard event file.

### Click, long and double

- **Click:** a short press.
- **Long:** hold the button, 0.9 s by default. Fn, M and X send their long
  key as soon as the time has passed. The knobs send it only when they are
  released, and only if the knob was not turned meanwhile, so that holding
  a knob before turning it never sends its long key.
- **Double:** press twice in quick succession, by default at most 0.25 s
  between the release and the second press. Only in layouts that have a
  double click; there a single click arrives only after this window.

### Pressed turn

In most layouts a knob that is turned while pressed sends a key of its own
(SHIFT + arrow). That press is then used up: it sends neither a click nor
the long key.

### Restart (reset)

If the panel no longer responds, **hold Fn for 2 seconds**. The panel
restarts and is back after a few seconds; the navigation device keeps
running and OpenSoar reconnects by itself. This works in every layout and
in flight as well.

Should the program of the panel itself hang, so that the normal restart is
not triggered, the panel still restarts after **5 seconds** at the latest
(emergency reset by a separate timer). For operation this only means: keep
Fn pressed until the panel restarts, 5 seconds at most.

**Firmware 4.3.x:** there the restart is still a long press (2 s) of the
**left knob**. From 4.4 on it is on Fn, because the knobs are held down to
be turned and a restart would get in the way. The Remote Stick keeps its
restart on the joystick.

### Mouse

The panel can move the mouse pointer in two ways:

- **Mouse key (layouts Basic2.1, Mouse1, Mouse2):** a click on Fn switches
  mouse mode on and off. In mouse mode the knobs move the pointer without
  being pressed.
- **Pressed turn (layout Special):** turning a knob while it is pressed
  moves the pointer and switches to mouse mode. After the release mouse
  mode stays on; turning while pressed again moves the pointer further.
  Turning without pressing, or pressing Fn, M or X, ends mouse mode; that
  first turn sends nothing yet.

In any mouse mode a click of the left knob is the left mouse button and a
click of the right knob the right mouse button.

## 2 Layouts

A layout is a key assignment. The panel stores several of them; the chosen
one is kept when the power is off and across firmware updates. In all
layouts the knobs turn the same way (section 4, turning direction), and a
long Fn is always the restart.

| No | Layout | Corresponds to / purpose | Fn | M | X | Right knob long |
|---:|---|---|---|---|---|---|
| 0 | Basic1.2 | like the earlier sketch RotaryModule (V1.1/1.2), no mouse | w | F1 | ESC, long x | t |
| 1 | Basic2.1 | like RotaryModuleV20PlusMouse, with mouse | mouse mode | F1, long m | ESC, long x | t |
| 2 | Basic4.1 | like RotaryEncoderButtonXCsoarV4 | w | F1, long m | ESC, long x | t |
| 3 | Standard | the new standard layout | w, double b | F1, long m, double d | ESC, long x, double f | t |
| 4 | Advanced | Standard with all double clicks | w, double b | F1, long m, double d | ESC, long x, double f | t |
| 5 | Alt1 | every key with ALT, for a second control unit | ALT+w | ALT+O | ALT+F11 | ALT+t |
| 6 | Alt2 | every key with CTRL; double Fn/M = app switch/hide app | CTRL+w | CTRL+O | CTRL+F11 | CTRL+t |
| 7 | Mouse1 | like Alt1, Fn = mouse mode | mouse mode | ALT+O | ALT+F11 | ALT+t |
| 8 | Mouse2 | like Alt2, Fn = mouse mode | mouse mode | CTRL+O | CTRL+F11 | CTRL+t |
| 9 | Special | like Standard, a pressed turn moves the mouse | w, double b | F1, long m, double d | ESC, long x, double f | t |
| 10 | Android1 | like Standard; click of Fn/M/X for Android (from 4.4.1) | hide app | app switch | power menu | t |
| 11 | Android2 | like Standard; double click of Fn/M/X for Android (from 4.4.1) | w, double hide app | F1, double app switch | ESC, double power menu | t |

Left knob: click Enter, long `e` in the layouts from Basic4.1 on. A pressed
turn sends SHIFT + arrow from Basic4.1 on (Special: mouse).

Meaning of the codes with OpenSoar's standard event file:

| Code | Effect |
|---|---|
| F1 | QuickMenu |
| ESC | back, close dialog |
| m | vario/audio menu (e.g. MacCready, volume) |
| x | quit or shut down |
| t | toggle speed to fly / vario; OpenSoar keeps the state |
| O with ALT/CTRL | QuickMenu for a second control unit |
| e, b, d, f, w | free for actions of your own in the event file |
| app switch | to the previous app (Android) |
| hide app | to the home screen (Android) |
| power menu | holds the power key for about 1 s: Android shows the menu for power off/restart |

The complete tables with all codes are in [LAYOUTS.md](../LAYOUTS.md).

### What the layouts need

- **Basic1.2, Basic2.1 and Special** work with every version of OpenSoar
  and XCSoar.
- The other layouts send keys with modifiers (SHIFT, ALT, CTRL). Only
  **OpenSoar 7.47.27 and later** tells these apart from the plain keys.
  Older versions and XCSoar see only the plain key: SHIFT + arrow then acts
  like the arrow, ALT+O like O.
- **Android1/Android2:** only useful on Android. Whether the power menu
  appears depends on the device; some devices open the assistant on a long
  press of the power button, which can be changed in the device's settings.
  On a PC this key may suspend or shut down the computer at once. When
  switching off, Android ends OpenSoar without asking; while a flight is
  being recorded, stop the logger or quit OpenSoar first, otherwise the IGC
  file stays unsigned.

### Choosing a layout

- **OpenSoar 7.46.26 and later:** select the panel in the device dialog and
  open "Manage"; OpenSoar offers the layouts the panel reports.
- **Older OpenSoar versions and XCSoar** know the panel only as a keyboard.
  It works there with the layout chosen last, Basic1.2 by default. Another
  layout can then only be chosen over the serial interface (appendix).

### Moving on from the earlier Arduino sketches

The panel used to be programmed with one of three Arduino sketches
(RotaryModuleV11, RotaryModuleV20PlusMouse, RotaryEncoderButtonXCsoarV4).
Today's firmware holds all three as layouts (Basic1.2, Basic2.1,
Basic4.1); you choose the matching layout instead of flashing a sketch.
The Arduino IDE is no longer needed for this.

The one difference: the turning direction is now the same in all layouts,
like the sketch V4. Whoever is used to the turning of RotaryModule 1.1/2.0
sets **Knobs = 3** (section 4).

## 3 Connecting and setting up

### OpenSoar

The automatic recognition of the panel, the choice of layout and the
settings come with **OpenSoar 7.46.26**. With older versions the keys
work, but without these options; updating OpenSoar is recommended.

1. Connect the panel by USB.
2. In OpenSoar's device settings choose a free device slot and set the port
   of the panel (Windows: the COM port named "SteFly Rotary Panel",
   Linux/OpenVario: ttyACM…). Choose the driver "SteFly Rotary Panel".
3. Set the layout and the times with "Manage" (section 4).

The keys work without this device slot as well, since the panel is an
ordinary USB keyboard to the operating system.

### Windows driver (optional)

On Windows keyboard and mouse work without a driver. The package
**SteFly-Devices-Driver.zip** only gives the panel its name in the Device
Manager ("SteFly Rotary Panel (COMx)" instead of "USB Serial Device"). It
installs no kernel driver of its own but uses usbser.sys of Windows. The
same package also covers the Remote Stick.

1. Extract the zip completely.
2. Right-click `install-cert.cmd` → "Run as administrator".
3. Run `install-driver.cmd` as administrator as well.
4. Unplug the panel and plug it in again.

## 4 Settings

Set under "Manage" of the panel in OpenSoar; they are stored in the panel:

| Setting | Range | Default | Meaning |
|---|---|---|---|
| DblClick | 100–1000 ms | 250 ms | window for the double click |
| LongPress | 300–1900 ms | 900 ms | time of a long press (the restart stays at 2 s) |
| MouseStep | 1–16 | 1 | distance of the mouse pointer per detent |
| Knobs | 0–7 | 0 | turning direction of the knobs, see below (from firmware 4.3.4) |

### Turning direction (Knobs)

By default (Knobs 0) the left knob moves up/down, clockwise down, and the
right knob left/right, clockwise right: clockwise always goes forward, to
the next field or to a larger value. Other habits are set with Knobs; it
applies to all layouts and stays when the layout is changed:

| Knobs | Left knob | Right knob | Like |
|---:|---|---|---|
| 0 | up/down, clockwise down | left/right, clockwise right | sketch V4, factory setting |
| 1 | left/right, clockwise right | up/down, clockwise down | knobs swapped |
| 2 | up/down, clockwise up | left/right, clockwise right | V4 with up/down reversed |
| 3 | left/right, clockwise right | up/down, clockwise up | RotaryModule 1.1/2.0, firmware up to 4.2 |

The values 4 to 7 also reverse left/right. The push keys of the knobs, the
restart and the mouse buttons stay where they are.

Until OpenSoar offers Knobs in its "Manage" dialog, it is set over the
serial interface (appendix), e.g. `$PSRCS,S,Knobs,3`.

## 5 Updating the firmware

New firmware comes as a package for Windows and for Linux, e.g.
`SteFly-RotaryPanel-Flash-v4.3.4-Windows.zip`. Updating needs a PC or
laptop; it cannot be done from the navigation device (OpenVario, SteFly
NAV, Android). Take the panel out or connect it to the PC with a long USB
cable.

The chosen layout is kept across the update (under its number, with the
keys of the new firmware). Check the settings (section 4) afterwards,
especially after an update from a very old firmware.

### Windows

1. Connect the panel to the PC by USB.
2. Extract the zip completely ("Extract all"). Started from inside the zip,
   the tool does not find its files.
3. Double-click `Flash-RotaryPanel-v<version>.cmd`. Nothing needs to be
   installed.
4. Wait until "firmware v<version> written" appears. Do not unplug the
   panel while it is written (a few seconds).

### Linux

1. Connect the panel by USB.
2. Extract the zip and run `sh flash-rotarypanel-v<version>.sh` in a
   terminal in this folder. If avrdude is missing, the tool offers to
   install it with the package manager.
3. The user needs access to the serial ports, on Debian, Ubuntu and
   Raspberry Pi OS as a member of the group `dialout`:
   `sudo usermod -a -G dialout $USER`, then log in again.

### If it fails

| Message | Cause and remedy |
|---|---|
| Exit code 1: neither firmware nor boot loader port found | The panel is not connected, or the cable only charges. Try another cable or USB port. |
| Exit code 2: no boot loader port appeared | Unplug the panel, plug it in again and start again. If the error keeps coming, the panel has no boot loader (see below). |
| Exit code 7: not unique | Several devices of the same kind are connected, or a device still reports itself as "Arduino Leonardo" (e.g. a panel with one of the earlier sketches). Connect only the panel and start again. |

A connected SteFly Remote Stick may stay plugged in; only the panel is
flashed.

Panels programmed without a boot loader show no COM port on Windows, only a
keyboard. They cannot be updated over USB; please contact SteFly in this
case.

## 6 Troubleshooting

| Observation | What to do |
|---|---|
| The keys no longer respond | Hold Fn for 2 s (5 s at most): the panel restarts (firmware 4.3.x: hold the left knob). |
| A knob turns "the wrong way" | Adjust the setting Knobs (section 4). |
| A pressed turn only moves the selection like a normal turn | OpenSoar before 7.47.27 and XCSoar do not tell SHIFT + arrow from the arrow. |
| STF does not toggle | The panel sends `t` (toggle). Use OpenSoar 7.46.26 or later with its standard event file, or add `t` to your own event file. |
| No layout choice in OpenSoar | Update OpenSoar to 7.46.26 or later. |
| The knobs move the mouse instead of the selection | Mouse mode is on: click Fn (Basic2.1, Mouse1/2) or turn a knob without pressing it (Special). |

## Appendix: commands over the serial interface

Where OpenSoar does not support it, the panel can be set from a terminal
program (9600 baud, line ending "Newline"), e.g. the serial monitor of the
Arduino IDE:

| Command | Effect |
|---|---|
| `$PSRCS,S,Layout,<no>` | choose a layout (number from section 2) |
| `$PSRCS,S,Knobs,<0..7>` | turning direction of the knobs |
| `$PSRCS,S,DblClick,<ms>` | double click window |
| `$PSRCS,S,LongPress,<ms>` | time of the long press |
| `$PSRCS,S,MouseStep,<n>` | mouse step |
| `$PSRCI,R,Settings` | show the settings |

Single keys can be changed as well; the [README](../README.md) describes
this in the section "Changing it for yourself".

SteFly · https://www.stefly.aero
