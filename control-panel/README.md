# PicoTouch control panel

A single web page that changes the PicoTouch settings over USB MIDI.

1. Plug in the PicoTouch.
2. Open `index.html` in Chrome or Edge. Safari does not support Web MIDI.
3. Click **Connect** and allow MIDI access. If the PicoTouch is not selected for you, choose it from the list.
4. Click **Send all settings** so the PicoTouch matches the panel. After that, each change is sent as you make it.

The firmware does not report its settings and goes back to its defaults when it loses power. The panel remembers your settings in the browser, so send them again after plugging the PicoTouch back in.

## Settings sent

All settings are control changes on MIDI channel 16, handled in `MIDI.ino`.

| CC | Setting | Values | Default |
| --- | --- | --- | --- |
| 13 | Debug messages | 0 off, 1 on | 0 |
| 14 | Split point | 0 to 127 | 127 |
| 15 | Channel B | 1 to 15 | 2 |
| 16 | Scale | 0 chromatic, 1 pentatonic | 1 |
| 17 | Transpose | 0 to 106, or 0 to 33 in pentatonic | 24 |
| 18 | Channel A | 1 to 15 | 1 |
| 19 | Recalibrate | 0, then 1 | |
| 20 | MIDI thru (serial) | 0 off, 1 on | 1 |
| 21, 22, 23 | CC number for knobs 1, 2, 3 | 0 off, 1 to 127 | 0 |
| 24 | Aftertouch | 0 off, 1 on | 1 |
| 25 | Touch pressure as control change | 0 off, 1 on | 1 |
| 26 | Notes | 0 off, 1 on | 1 |
| 27 | CC number for touch pressure | 0 off, 1 to 127 (also switches it on) | 14 |

The firmware accepts a transpose of up to 106 in pentatonic too, but its note table ends at 33 plus the 21 pads, so the panel stops there.
