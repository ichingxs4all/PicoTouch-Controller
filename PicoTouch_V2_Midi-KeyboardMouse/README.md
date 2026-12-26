# PicoTouch V2: MIDI, keyboard and mouse

Firmware for a Raspberry Pi Pico with 21 touch pads (GP2 to GP22) and 3 pots (A0 to A2).
It starts in MIDI mode. Send CC 28 on MIDI channel 16 to switch to keyboard or mouse mode.

## Building

In the Arduino IDE, install the [arduino-pico](https://github.com/earlephilhower/arduino-pico) core,
choose the board Raspberry Pi Pico, and set **Tools > USB Stack** to **Adafruit TinyUSB**.
Libraries: MIDI Library, Control Surface and TouchyTouch.

## Settings

Send these as control changes on channel 16, over USB or serial MIDI.
Settings are not stored: they return to the defaults at power-up.

| CC | Setting | Values | Default |
|----|---------|--------|---------|
| 13 | Debug output on the serial port | 0 off, 1 on | 0 |
| 14 | Split point | 0 to 127 | 127 |
| 15 | MIDI channel B, for pads above the split | 1 to 15 | 2 |
| 16 | Scale | 0 chromatic, 1 pentatonic | 1 |
| 17 | Transpose | 0 to 106 | 24 |
| 18 | MIDI channel A | 1 to 15 | 1 |
| 19 | Recalibrate the pads | 1 to calibrate, 0 to re-arm (send 0 first after power-up) | |
| 20 | Serial MIDI thru | 0 off, 1 on | 1 |
| 21, 22, 23 | CC number sent by pot 1, 2, 3 | 0 off, 1 to 127 | 0 |
| 24 | Aftertouch | 0 off, 1 on | 1 |
| 25 | Touch CC | 0 off, 1 on | 1 |
| 26 | Notes | 0 off, 1 on | 1 |
| 27 | CC number for touch CC | 0 off, 1 to 127 | 14 |
| 28 | What the pads do | 0 MIDI, 1 keyboard, 2 mouse | 0 |
| 29 | Pads also send MIDI in keyboard and mouse mode | 0 no, 1 yes | 0 |
| 30 | Pointer speed | 1 to 127 | 40 |
| 31 | Pots move the mouse in mouse mode | 0 no, 1 yes | 1 |
| 32 | Report all settings | send 1 | |
| 40 to 60 | Key for pad 1 to 21 | see below | |

After CC 32 with value 1, the PicoTouch sends its settings over USB on channel 16 with the same
CC numbers, and ends with CC 32 value 0.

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
