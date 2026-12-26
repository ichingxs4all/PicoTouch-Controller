# PicoTouch V2: MIDI, keyboard and mouse

Firmware for a Raspberry Pi Pico with 21 touch pads (GP2 to GP22) and 3 pots (A0 to A2).
It always starts in MIDI mode. Use the control panel to switch to keyboard or mouse mode.

## Building

In the Arduino IDE, install the [arduino-pico](https://github.com/earlephilhower/arduino-pico) core,
choose the board Raspberry Pi Pico, and set **Tools > USB Stack** to **Adafruit TinyUSB**.
Libraries: MIDI Library, Control Surface and TouchyTouch.

`PanelPage.cpp` is a copy of the control panel page, for the USB drive. After changing
`control-panel/index.html`, run `python3 tools/embed_panel.py` before building.

## USB drive

The PicoTouch also shows up as a small read-only drive named PICOTOUCH, a few seconds after you plug it
in. It holds the control panel: open `PicoTouch control panel.html` in Chrome or Edge. Safari can't use
MIDI, so if that is your default browser, right-click the file and choose Open With.

Eject the drive before you unplug the PicoTouch, or macOS says "Disk Not Ejected Properly". Nothing is
damaged if you don't, because the drive can't be written to. You can eject it as soon as the page is
open: the page, MIDI, keyboard and mouse keep working. The drive comes back when you plug the PicoTouch
in again.

## Settings

Send these as control changes on channel 16, over USB or serial MIDI.
Settings are lost at power-off unless you save them in a [preset](#presets).

| CC | Setting | Values | Default |
|----|---------|--------|---------|
| 13 | Debug output on the serial port | 0 off, 1 on | 0 |
| 14 | Split point: notes above it go to channel B | 0 to 127, 127 is no split | 127 |
| 15 | MIDI channel B, for notes above the split | 1 to 15 | 2 |
| 16 | Scale | 0 to 26, see below | 1 |
| 17 | Transpose | 0 to 106 | 24 |
| 18 | MIDI channel A | 1 to 15 | 1 |
| 19 | Recalibrate the pads | 1 to calibrate, 0 to re-arm (send 0 first after power-up) | |
| 20 | Serial MIDI thru | 0 off, 1 on | 1 |
| 21, 22, 23 | CC number sent by pot 1, 2, 3 | 0 off, 1 to 127 | 0 |
| 24 | Aftertouch | 0 off, 1 on | 0 |
| 25 | Touch CC: pressing harder sends a control change | 0 off, 1 on | 0 |
| 26 | Notes | 0 off, 1 on | 1 |
| 27 | CC number for touch CC | 0 off, 1 to 127 (also switches it on) | 14, reported as 0 while off |
| 28 | What the pads do | 0 MIDI, 1 keyboard, 2 mouse (1 and 2 need the unlock below) | 0 |
| 29 | Pads also send MIDI in keyboard and mouse mode | 0 no, 1 yes | 0 |
| 30 | Pointer speed | 1 to 127 | 40 |
| 31 | Pots move the mouse in mouse mode | 0 no, 1 yes | 1 |
| 32 | Report all settings | send 1 | |
| 33, 34 | Unlock for keyboard and mouse mode, and for saving a preset | see below | |
| 35 | Save the settings in a preset | 1 to 8 (needs the unlock below) | |
| 36 | Load a preset | 1 to 8 | |
| 37 | Factory defaults | send 1 | |
| 40 to 60 | Key for pad 1 to 21 | see below | |

After CC 32 with value 1, the PicoTouch sends its settings over USB on channel 16 with the same
CC numbers, and ends with CC 32 value 0. It also sends this by itself after saving or loading a preset
and after a factory default. The report includes CC 36 with the preset last loaded or saved (0 for
none), and CC 38 and 39 with the presets that are filled: bits 0 to 3 are presets 1 to 4 in CC 38,
and presets 5 to 8 in CC 39.

## Presets

The PicoTouch keeps 8 presets in its flash memory. A preset holds all settings except the mode, so
loading one never turns on the keyboard or mouse. At power-up it loads the preset you last loaded or
saved. Loading an empty preset does nothing.

Factory default restores the original settings and MIDI mode, also for the next power-up. It does not
erase the presets.

Saving needs the same unlock as switching to keyboard or mouse mode: CC 33 value 80, CC 34 value 84,
then CC 35, over USB. The PicoTouch pauses briefly while it writes to flash. After a load or a factory
default it writes 2 seconds later, so wait a moment before unplugging it.

## Switching to keyboard or mouse mode

Only the control panel can do this, so stray MIDI from a DAW or another device can't make the
PicoTouch type or click. The panel sends three control changes over USB on channel 16, with no other
channel 16 control change in between: CC 33 value 80, CC 34 value 84, then CC 28 value 1 or 2.
Without the first two, CC 28 value 1 or 2 is ignored, and from the serial MIDI input it is always ignored.
Each unlock works for one switch.

CC 28 value 0 goes back to MIDI mode at any time, from USB or serial MIDI, without the unlock.

## Scales

| CC 16 | Scale | Semitones from the root |
|-------|-------|-------------------------|
| 0 | Chromatic | 0 1 2 3 4 5 6 7 8 9 10 11 |
| 1 | Pentatonic (black keys) | 1 3 6 8 10 |
| 2 | Major | 0 2 4 5 7 9 11 |
| 3 | Minor | 0 2 3 5 7 8 10 |
| 4 | Harmonic Minor | 0 2 3 5 7 8 11 |
| 5 | Penta Major | 0 2 4 7 9 |
| 6 | Penta Minor | 0 3 5 7 10 |
| 7 | Hirajoshi | 0 2 3 7 8 |
| 8 | Insen | 0 1 5 7 10 |
| 9 | Iwato | 0 1 5 6 10 |
| 10 | Minyo | 0 2 5 7 9 |
| 11 | Fifths | 0 7 |
| 12 | Triad Major | 0 4 7 |
| 13 | Triad Minor | 0 3 7 |
| 14 | Dorian | 0 2 3 5 7 9 10 |
| 15 | Phrygian | 0 1 3 5 7 8 10 |
| 16 | Lydian | 0 2 4 6 7 9 11 |
| 17 | Mixolydian | 0 2 4 5 7 9 10 |
| 18 | Aeolian | 0 2 3 5 7 8 10 |
| 19 | Locrian | 0 1 3 5 6 8 10 |
| 20 | Blues Minor | 0 3 5 6 7 10 |
| 21 | Blues Major | 0 2 3 4 7 9 |
| 22 | Romanian | 0 2 3 6 7 9 10 |
| 23 | Whole Tone | 0 2 4 6 8 10 |
| 24 | Harmonics | 0 4 7 10 |
| 25 | Hexany | 0 4 5 7 8 |
| 26 | Diminished | 0 2 3 5 6 8 9 11 |

Scales 2 to 26 come from the [Plinky](https://github.com/plinkysynth/plinky_public) synth.
Harmonics and Hexany are microtonal there; here they use the nearest semitones. Plinky's Just scale
is left out, because in semitones it is the same as Major.

Transpose is the note of pad 1, and each next pad plays the next step of the scale. Scale 1 is
different, as in the original sketch: transpose counts steps of that scale, so pad 1 plays note 56
at the default of 24. Pads that would go above the MIDI range (or past step 53 of scale 1) play no note.

The split compares the note that sounds: the split note itself and lower notes go to channel A,
higher notes to channel B.

## Keyboard mode

A key stays down as long as you touch the pad. Up to six keys plus modifiers can be held.
Pads 1 to 10 are `1` to `9` and `0`; pads 11 to 21 are `A` to `K`.

To change a key, send its [USB HID usage code](https://usb.org/document-library/hid-usage-tables-15)
(4 to 115, page "Keyboard/Keypad") on the CC for that pad. 0 means no key. Values 120 to 127 are
left Ctrl, Shift, Alt and GUI, then right Ctrl, Shift, Alt and GUI. Codes are key positions, so the
letter that appears depends on the computer's keyboard layout.

## Mouse mode

| Pad | Action |
|-----|--------|
| 1, 2, 3 | Left, right, middle button |
| 4, 5 | Back, forward button |
| 6 | Slow while held (a quarter of the speed) |
| 7 | Fast while held (three times the speed) |
| 8, 9, 10, 11 | Move left, down, up, right (touch two for a diagonal) |
| 12, 13, 14, 15 | Scroll up, down, left, right |
| 16 to 21 | Nothing |

Pot 1 moves the pointer left and right, pot 2 up and down, and pot 3 scrolls.
The pad layout is at the top of `KeyboardMouse.ino`.
