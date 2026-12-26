# PicoTouch control panel

A single web page that changes the PicoTouch settings over USB MIDI.

1. Plug in the PicoTouch.
2. Open <https://ichingxs4all.github.io/PicoTouch-Controller/> in Chrome or Edge, or the `index.html` in this folder if you are offline. Safari does not support Web MIDI.
3. Click **Connect** and allow MIDI access. If the PicoTouch is not selected for you, choose it from the list.
4. The panel shows the settings that are on the PicoTouch. After that, each change is sent as you make it.

## Presets

The PicoTouch itself stores 8 presets. The panel keeps no copy of the settings.

- **Save** stores the current settings in the chosen preset. If that would replace another preset, click a second time to confirm.
- **Load** makes the chosen preset current.
- **Factory default** restores the original settings and MIDI mode. The 8 presets are kept.

The PicoTouch starts with the preset that was last saved or loaded, or with the factory defaults if you used that button last. Changes that you don't save to a preset are lost when it loses power.

Firmware without presets still takes the other settings. The original firmware also can't report its settings, so load the latest firmware to use everything here.

## Pad modes

The PicoTouch always starts in MIDI mode. It changes only when you switch on **Keyboard** or **Mouse** in the panel. One can be on at a time, and with both off the pads play MIDI. The switches show the mode the PicoTouch is in: presets do not include the mode, so loading one never turns those modes on.

- **MIDI** plays notes, as before.
- **Keyboard** types a key for each pad. Click a pad in the panel to change its key. Keys are positions on the keyboard, so the letter typed follows the computer's keyboard layout.
- **Mouse** uses the pads to click, move and scroll, and optionally the knobs to move the pointer.

## Settings sent

All settings are control changes on MIDI channel 16, handled in `MIDI.ino`.

| CC | Setting | Values | Default |
| --- | --- | --- | --- |
| 13 | Debug messages | 0 off, 1 on | 0 |
| 14 | Split point: higher notes go to channel B | 0 to 126, 127 no split | 127 |
| 15 | Channel B | 1 to 15 | 2 |
| 16 | Scale | 0 chromatic, 1 pentatonic (black keys), 2 to 26 the Plinky scales listed in the sketch's README | 1 |
| 17 | Transpose | 0 to 106, or 0 to 33 in scale 1 | 24 |
| 18 | Channel A | 1 to 15 | 1 |
| 19 | Recalibrate | 0, then 1 | |
| 20 | MIDI thru (serial) | 0 off, 1 on | 1 |
| 21, 22, 23 | CC number for knobs 1, 2, 3 | 0 off, 1 to 127 | 0 |
| 24 | Aftertouch | 0 off, 1 on | 0 |
| 25 | Touch pressure as control change | 0 off, 1 on | 0 |
| 26 | Notes | 0 off, 1 on | 1 |
| 27 | CC number for touch pressure | 0 off, 1 to 127 (also switches it on) | 14 |
| 28 | Pad mode | 0 MIDI, 1 keyboard, 2 mouse. 1 and 2 need the unlock right before them | 0 |
| 29 | Also send MIDI in keyboard and mouse modes | 0 off, 1 on | 0 |
| 30 | Pointer speed | 1 to 127 | 40 |
| 31 | Knobs move the pointer in mouse mode | 0 off, 1 on | 1 |
| 32 | Settings request | 1 asks for all settings; the PicoTouch ends its answer with 0 | |
| 33, 34 | Unlock | 33 with value 80, then 34 with value 84, then 28 or 35. Works once | |
| 35 | Save preset | 1 to 8. Needs the unlock right before it | |
| 36 | Load preset | 1 to 8. In the PicoTouch's answer: the preset in use, or 0 | |
| 37 | Factory default | 1 | |
| 38, 39 | Filled presets, only in the PicoTouch's answer | Bits 0 to 3 for presets 1 to 4, and for 5 to 8 | |
| 40 to 60 | Key for pads 1 to 21 | USB HID usage code: 0 none, 4 to 115, or 120 to 127 for Ctrl, Shift, Alt and Win / Cmd (left, then right) | 1 to 9, 0, A to K |

Transpose is the root note, played by pad 1. Scale 1 is the exception: there it counts steps of the scale, and the panel stops at 33 so that every pad has a note.
