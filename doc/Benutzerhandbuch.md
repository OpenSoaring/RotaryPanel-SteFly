# SteFly Rotary Panel – Benutzerhandbuch

Gilt für die Firmware ab 4.4 (aktuell 4.4.1); Unterschiede zu 4.3 sind
vermerkt. English version: [UserGuide.md](UserGuide.md)

Das SteFly Rotary Panel ist ein Bedienteil mit zwei Drehknöpfen und drei
Tasten für OpenSoar oder XCSoar. Es wird per USB an das Navigationsgerät
angeschlossen (OpenVario, SteFly NAV, Android-Gerät oder PC) und meldet sich
dort als Tastatur und Maus. Zusätzlich hat es eine serielle Schnittstelle,
über die OpenSoar es erkennt und einstellt.

Das Panel ist dasselbe Gerät wie der SteFly Remote Stick, nur mit
Drehknöpfen statt Joystick. Beide lassen sich gleichzeitig anschließen.

## 1 Bedienelemente

| Element | Aufgabe in der Grundbelegung |
|---|---|
| Linker Knopf drehen | auf/ab: im Uhrzeigersinn nach unten (nächstes Feld) |
| Linker Knopf drücken | Enter (bestätigen) |
| Rechter Knopf drehen | links/rechts: im Uhrzeigersinn nach rechts (größerer Wert) |
| Rechter Knopf drücken | Enter; lang: Sollfahrt/Vario umschalten |
| Fn | je nach Layout; **2 s halten = Neustart des Panels** |
| M | QuickMenu (F1) |
| X | Zurück/Schließen (ESC); lang: Beenden |

Welche Aktion eine Taste in OpenSoar auslöst, legt die Event-Datei (.xci)
des Programms fest. Das Panel sendet nur Tastencodes; die Tabellen unten
nennen die Wirkung mit der Standard-Event-Datei von OpenSoar.

### Klick, lang und doppelt

- **Klick:** kurz drücken.
- **Lang:** gedrückt halten, ab Werk 0,9 s. Bei Fn, M und X kommt die
  Lang-Taste, sobald die Zeit erreicht ist. Bei den Knöpfen kommt sie erst
  beim Loslassen, und nur wenn der Knopf dabei nicht gedreht wurde; so löst
  ein gehaltener Knopf vor dem Drehen nie seine Lang-Taste aus.
- **Doppelt:** zweimal schnell hintereinander drücken, ab Werk höchstens
  0,25 s zwischen Loslassen und zweitem Drücken. Nur in Layouts, die einen
  Doppelklick vorsehen; dort kommt ein einfacher Klick erst nach Ablauf
  dieses Fensters an.

### Gedrückt drehen

In den meisten Layouts sendet ein Knopf, der gedrückt gedreht wird, eine
eigene Taste (SHIFT + Pfeil). Dieser Druck ist damit verbraucht: Er löst
weder Klick noch Lang-Taste aus.

### Neustart (Reset)

Reagiert das Panel nicht mehr, **Fn 2 Sekunden gedrückt halten**. Das Panel
startet neu und ist nach wenigen Sekunden wieder da; das Navigationsgerät
läuft weiter, OpenSoar verbindet sich von selbst wieder. Das geht in jedem
Layout und auch im Flug.

Sollte das Programm des Panels selbst hängen, sodass der normale Neustart
nicht ausgelöst wird, startet das Panel spätestens nach **5 Sekunden**
Halten trotzdem neu (Not-Reset über einen eigenen Zeitgeber). Für die
Bedienung heißt das nur: Fn gedrückt halten, bis das Panel neu startet,
höchstens 5 Sekunden.

**Firmware 4.3.x:** Dort ist der Neustart noch ein langer Druck (2 s) auf
den **linken Knopf**. Ab 4.4 liegt er auf Fn, weil die Knöpfe zum Drehen
gedrückt gehalten werden und ein Neustart dabei stören würde. Der Remote
Stick behält seinen Neustart auf dem Joystick.

### Maus

Das Panel kann den Mauszeiger auf zwei Arten bewegen:

- **Maus-Taste (Layouts Basic2.1, Mouse1, Mouse2):** Ein Klick auf Fn
  schaltet den Maus-Modus ein und aus. Im Maus-Modus bewegen die Knöpfe den
  Zeiger, ohne gedrückt zu werden.
- **Gedrückt drehen (Layout Special):** Einen Knopf gedrückt drehen bewegt
  den Zeiger und schaltet in den Maus-Modus. Nach dem Loslassen bleibt der
  Maus-Modus; erneut gedrückt drehen bewegt den Zeiger weiter. Drehen ohne
  Drücken oder ein Druck auf Fn, M oder X beendet den Maus-Modus; diese
  erste Drehung sendet noch nichts.

In jedem Maus-Modus ist ein Klick auf den linken Knopf die linke, ein Klick
auf den rechten Knopf die rechte Maustaste.

## 2 Layouts

Ein Layout ist eine Tastenbelegung. Das Panel hat mehrere davon gespeichert;
das gewählte bleibt auch nach dem Ausschalten und nach einem Firmware-Update
erhalten. In allen Layouts drehen die Knöpfe gleich (Abschnitt 4,
Drehrichtung), und Fn lang ist immer der Neustart.

| Nr | Layout | Entspricht / Zweck | Fn | M | X | Rechter Knopf lang |
|---:|---|---|---|---|---|---|
| 0 | Basic1.2 | wie der frühere Sketch RotaryModule (V1.1/1.2), ohne Maus | w | F1 | ESC, lang x | t |
| 1 | Basic2.1 | wie RotaryModuleV20PlusMouse, mit Maus | Maus-Modus | F1, lang m | ESC, lang x | t |
| 2 | Basic4.1 | wie RotaryEncoderButtonXCsoarV4 | w | F1, lang m | ESC, lang x | t |
| 3 | Standard | die neue Standardbelegung | w, doppelt b | F1, lang m, doppelt d | ESC, lang x, doppelt f | t |
| 4 | Advanced | Standard mit allen Doppelklicks | w, doppelt b | F1, lang m, doppelt d | ESC, lang x, doppelt f | t |
| 5 | Alt1 | alle Tasten mit ALT, für ein zweites Bedienteil | ALT+w | ALT+O | ALT+F11 | ALT+t |
| 6 | Alt2 | alle Tasten mit CTRL; doppelt Fn/M = App-Wechsel/App verbergen | CTRL+w | CTRL+O | CTRL+F11 | CTRL+t |
| 7 | Mouse1 | wie Alt1, Fn = Maus-Modus | Maus-Modus | ALT+O | ALT+F11 | ALT+t |
| 8 | Mouse2 | wie Alt2, Fn = Maus-Modus | Maus-Modus | CTRL+O | CTRL+F11 | CTRL+t |
| 9 | Special | wie Standard, gedrückt drehen bewegt die Maus | w, doppelt b | F1, lang m, doppelt d | ESC, lang x, doppelt f | t |
| 10 | Android1 | wie Standard; Klick Fn/M/X für Android (ab 4.4.1) | App verbergen | App-Wechsel | Ausschaltmenü | t |
| 11 | Android2 | wie Standard; Doppelklick Fn/M/X für Android (ab 4.4.1) | w, doppelt App verbergen | F1, doppelt App-Wechsel | ESC, doppelt Ausschaltmenü | t |

Linker Knopf: Klick Enter, in den Layouts ab Basic4.1 lang `e`. Gedrückt
drehen sendet ab Basic4.1 SHIFT + Pfeil (Special: Maus).

Bedeutung der Codes mit der Standard-Event-Datei von OpenSoar:

| Code | Wirkung |
|---|---|
| F1 | QuickMenu |
| ESC | zurück, Dialog schließen |
| m | Vario-/Audio-Menü (z.B. MacCready, Lautstärke) |
| x | Beenden bzw. Ausschalten |
| t | Sollfahrt/Vario umschalten; den Zustand führt OpenSoar |
| O mit ALT/CTRL | QuickMenu-Ersatz für ein zweites Bedienteil |
| e, b, d, f, w | frei für eigene Aktionen in der Event-Datei |
| App-Wechsel | zur vorigen App (Android) |
| App verbergen | zum Startbildschirm (Android) |
| Ausschaltmenü | hält die Power-Taste etwa 1 s: Android zeigt das Menü Ausschalten/Neustart |

Die vollständigen Tabellen mit allen Codes stehen in
[LAYOUTS.md](../LAYOUTS.md).

### Was die Layouts voraussetzen

- **Basic1.2, Basic2.1 und Special** funktionieren mit jeder OpenSoar- und
  XCSoar-Version.
- Die übrigen Layouts senden Tasten mit Zusatztasten (SHIFT, ALT, CTRL).
  Diese kann erst **OpenSoar ab 7.47.27** von den einfachen Tasten
  unterscheiden. Ältere Versionen und XCSoar sehen nur die einfache Taste:
  SHIFT + Pfeil wirkt dann wie der Pfeil, ALT+O wie O.
- **Android1/Android2:** nur unter Android sinnvoll. Ob das Ausschaltmenü
  erscheint, hängt vom Gerät ab; manche Geräte öffnen bei langem Druck auf
  die Power-Taste den Assistenten, das lässt sich in den Einstellungen des
  Geräts ändern. An einem PC kann diese Taste den Rechner sofort schlafen
  legen oder ausschalten. Beim Ausschalten beendet Android OpenSoar ohne
  Rückfrage; während eine Aufzeichnung läuft, vorher den Logger stoppen
  oder OpenSoar beenden, sonst bleibt die IGC-Datei unsigniert.

### Layout wählen

- **OpenSoar ab 7.46.26:** Im Gerätedialog das Panel auswählen und
  „Verwalten“ öffnen; dort zeigt OpenSoar die Layouts, die das Panel meldet,
  zur Auswahl an.
- **Ältere OpenSoar-Versionen und XCSoar** kennen das Panel nur als
  Tastatur. Es arbeitet dort mit dem Layout, das zuletzt gewählt war; ab
  Werk ist das Basic1.2. Ein anderes Layout lässt sich in diesem Fall nur
  über die serielle Schnittstelle wählen (Anhang).

### Umstieg von den früheren Arduino-Sketchen

Früher wurde das Panel mit einem von drei Arduino-Sketchen programmiert
(RotaryModuleV11, RotaryModuleV20PlusMouse, RotaryEncoderButtonXCsoarV4).
Die heutige Firmware enthält alle drei als Layouts (Basic1.2, Basic2.1,
Basic4.1); man wählt das passende Layout, statt einen Sketch zu flashen.
Die Arduino IDE wird dafür nicht mehr gebraucht.

Einziger Unterschied: Die Drehrichtung ist jetzt in allen Layouts
einheitlich wie beim Sketch V4. Wer die Drehrichtung von RotaryModule
1.1/2.0 gewohnt ist, stellt **Knobs = 3** ein (Abschnitt 4).

## 3 Anschließen und einrichten

### OpenSoar

Die automatische Erkennung des Panels, die Layout-Auswahl und die
Einstellungen gibt es ab **OpenSoar 7.46.26**. Mit älteren Versionen
funktionieren die Tasten, aber ohne diese Möglichkeiten; ein Update von
OpenSoar wird empfohlen.

1. Panel per USB anschließen.
2. In OpenSoar unter den Geräte-Einstellungen einen freien Geräteplatz
   wählen und den Port des Panels einstellen (Windows: der COM-Port mit
   „SteFly Rotary Panel“, Linux/OpenVario: ttyACM…). Als Treiber
   „SteFly Rotary Panel“ wählen.
3. Mit „Verwalten“ das Layout und die Zeiten einstellen (Abschnitt 4).

Die Tasten wirken auch ohne diesen Geräteplatz, denn das Panel ist für das
Betriebssystem eine gewöhnliche USB-Tastatur.

### Windows-Treiber (optional)

Unter Windows funktionieren Tastatur und Maus ohne Treiber. Das Paket
**SteFly-Devices-Driver.zip** gibt dem Panel im Geräte-Manager nur seinen
Namen („SteFly Rotary Panel (COMx)“ statt „Serielles USB-Gerät“). Es enthält
keinen eigenen Kerneltreiber, sondern nutzt den Windows-eigenen usbser.sys.
Dasselbe Paket gilt auch für den Remote Stick.

1. Zip vollständig entpacken.
2. `install-cert.cmd` mit Rechtsklick → „Als Administrator ausführen“.
3. `install-driver.cmd` ebenso als Administrator ausführen.
4. Panel abziehen und wieder anstecken.

## 4 Einstellungen

In OpenSoar unter „Verwalten“ des Panels einstellbar; sie bleiben im Panel
gespeichert:

| Einstellung | Bereich | Ab Werk | Bedeutung |
|---|---|---|---|
| DblClick | 100–1000 ms | 250 ms | Fenster für den Doppelklick |
| LongPress | 300–1900 ms | 900 ms | Zeit für einen langen Druck (der Neustart bleibt bei 2 s) |
| MouseStep | 1–16 | 1 | Weg des Mauszeigers je Raste |
| Knobs | 0–7 | 0 | Drehrichtung der Knöpfe, siehe unten (ab Firmware 4.3.4) |

### Drehrichtung (Knobs)

Ab Werk (Knobs 0) bewegt der linke Knopf auf/ab, im Uhrzeigersinn nach
unten, der rechte links/rechts, im Uhrzeigersinn nach rechts: Im
Uhrzeigersinn geht es immer vorwärts, zum nächsten Feld oder zu einem
größeren Wert. Andere Gewohnheiten stellt die Einstellung Knobs ein; sie
gilt für alle Layouts und bleibt beim Layout-Wechsel erhalten:

| Knobs | Linker Knopf | Rechter Knopf | Wie |
|---:|---|---|---|
| 0 | auf/ab, Uhrzeigersinn ab | links/rechts, Uhrzeigersinn rechts | Sketch V4, ab Werk |
| 1 | links/rechts, Uhrzeigersinn rechts | auf/ab, Uhrzeigersinn ab | Knöpfe getauscht |
| 2 | auf/ab, Uhrzeigersinn auf | links/rechts, Uhrzeigersinn rechts | V4 mit umgekehrtem auf/ab |
| 3 | links/rechts, Uhrzeigersinn rechts | auf/ab, Uhrzeigersinn auf | RotaryModule 1.1/2.0, Firmware bis 4.2 |

Die Werte 4 bis 7 kehren zusätzlich links/rechts um. Die Tasten der Knöpfe,
der Neustart und die Maustasten bleiben, wo sie sind.

Bis OpenSoar die Einstellung Knobs im Dialog „Verwalten“ anbietet, wird sie
über die serielle Schnittstelle gesetzt (Anhang), z.B. `$PSRCS,S,Knobs,3`.

## 5 Firmware aktualisieren

Neue Firmware gibt es als Paket für Windows und für Linux, z.B.
`SteFly-RotaryPanel-Flash-v4.3.4-Windows.zip`. Zum Aktualisieren braucht
man einen PC oder Laptop; vom Navigationsgerät aus (OpenVario, SteFly NAV,
Android) geht es nicht. Das Panel wird dazu ausgebaut oder mit einem
langen USB-Kabel an den PC angeschlossen.

Das gewählte Layout bleibt beim Update erhalten (unter seiner Nummer, mit den
Tasten der neuen Firmware). Die Einstellungen (Abschnitt 4) danach kurz
prüfen, vor allem nach einem Update von einer sehr alten Firmware.

### Windows

1. Panel per USB an den PC anschließen.
2. Das Zip vollständig entpacken („Alle extrahieren“). Aus dem Zip heraus
   gestartet findet das Werkzeug seine Dateien nicht.
3. `Flash-RotaryPanel-v<Version>.cmd` doppelklicken. Es muss nichts
   installiert werden.
4. Warten, bis „firmware v<Version> written“ erscheint. Das Panel während
   des Schreibens (einige Sekunden) nicht abziehen.

### Linux

1. Panel per USB anschließen.
2. Das Zip entpacken und in einem Terminal in diesem Ordner
   `sh flash-rotarypanel-v<Version>.sh` aufrufen. Fehlt avrdude, bietet das
   Werkzeug an, es über die Paketverwaltung zu installieren.
3. Der Benutzer braucht Zugriff auf die seriellen Ports, unter Debian,
   Ubuntu und Raspberry Pi OS als Mitglied der Gruppe `dialout`:
   `sudo usermod -a -G dialout $USER`, danach neu anmelden.

### Wenn es nicht klappt

| Meldung | Ursache und Abhilfe |
|---|---|
| Exit-Code 1: weder Firmware- noch Bootloader-Port gefunden | Panel nicht angeschlossen oder ein Kabel, das nur lädt. Anderes Kabel oder anderen USB-Anschluss versuchen. |
| Exit-Code 2: kein Bootloader-Port erschienen | Panel abziehen, wieder anstecken, neu starten. Kommt der Fehler immer wieder, hat das Panel keinen Bootloader (siehe unten). |
| Exit-Code 7: nicht eindeutig | Mehrere Geräte derselben Art angeschlossen, oder ein Gerät meldet sich noch als „Arduino Leonardo“ (z.B. ein Panel mit einem der früheren Sketche). Nur das Panel anschließen und neu starten. |

Ein angeschlossener SteFly Remote Stick darf stecken bleiben; geflasht wird
nur das Panel.

Panels, die ohne Bootloader programmiert wurden, zeigen unter Windows
keinen COM-Port, sondern nur eine Tastatur. Sie lassen sich nicht per USB
aktualisieren; in diesem Fall bitte bei SteFly melden.

## 6 Fehlersuche

| Beobachtung | Was tun |
|---|---|
| Tasten reagieren nicht mehr | Fn 2 s (höchstens 5 s) halten: das Panel startet neu (Firmware 4.3.x: linken Knopf halten). |
| Ein Knopf dreht „falsch herum“ | Einstellung Knobs anpassen (Abschnitt 4). |
| Gedrückt drehen bewegt nur die Auswahl wie normales Drehen | OpenSoar vor 7.47.27 und XCSoar unterscheiden SHIFT + Pfeil nicht vom Pfeil. |
| STF schaltet nicht um | Das Panel sendet `t` (umschalten). OpenSoar ab 7.46.26 mit seiner Standard-Event-Datei verwenden, bzw. eine eigene Event-Datei um `t` ergänzen. |
| Keine Layout-Auswahl in OpenSoar | OpenSoar auf 7.46.26 oder neuer aktualisieren. |
| Knöpfe bewegen die Maus statt der Auswahl | Maus-Modus ist an: Fn klicken (Basic2.1, Mouse1/2) bzw. einen Knopf ohne Drücken drehen (Special). |

## Anhang: Befehle über die serielle Schnittstelle

Für Fälle ohne OpenSoar-Unterstützung lässt sich das Panel über ein
Terminalprogramm einstellen (9600 Baud, Zeilenende „Newline“), z.B. mit dem
seriellen Monitor der Arduino IDE:

| Befehl | Wirkung |
|---|---|
| `$PSRCS,S,Layout,<Nr>` | Layout wählen (Nummer aus Abschnitt 2) |
| `$PSRCS,S,Knobs,<0..7>` | Drehrichtung der Knöpfe |
| `$PSRCS,S,DblClick,<ms>` | Doppelklick-Fenster |
| `$PSRCS,S,LongPress,<ms>` | Zeit für den langen Druck |
| `$PSRCS,S,MouseStep,<n>` | Mausschritt |
| `$PSRCI,R,Settings` | Einstellungen anzeigen |

Einzelne Tasten lassen sich ebenfalls ändern; das beschreibt die
[README](../README.md) im Abschnitt „Changing it for yourself“.

SteFly · https://www.stefly.aero
