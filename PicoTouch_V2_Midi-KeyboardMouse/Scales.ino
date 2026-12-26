// Scales, selected with CC 16.
//
// 0 and 1 are the original PicoTouch scales. The others are the scales of the
// Plinky synth, in Plinky's order (scaletab in params.h, MIT licensed):
// https://github.com/plinkysynth/plinky_public
//
// Harmonics and Hexany are microtonal on Plinky. Here they use the nearest
// semitones. Plinky's Just scale is left out: in semitones it equals Major.

const int SCALE_CHROMATIC = 0;
const int SCALE_BLACK_KEYS = 1;  // Uses pentatonicTable

struct Scale {
  const char *name;
  uint8_t length;       // Number of notes per octave
  uint8_t semitones[12];  // Distance of each note from the root
};

const Scale scales[] = {
  { "Chromatic", 12, { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 } },
  { "Pentatonic (black keys)", 5, { 1, 3, 6, 8, 10 } },
  { "Major", 7, { 0, 2, 4, 5, 7, 9, 11 } },
  { "Minor", 7, { 0, 2, 3, 5, 7, 8, 10 } },
  { "Harmonic Minor", 7, { 0, 2, 3, 5, 7, 8, 11 } },
  { "Penta Major", 5, { 0, 2, 4, 7, 9 } },
  { "Penta Minor", 5, { 0, 3, 5, 7, 10 } },
  { "Hirajoshi", 5, { 0, 2, 3, 7, 8 } },
  { "Insen", 5, { 0, 1, 5, 7, 10 } },
  { "Iwato", 5, { 0, 1, 5, 6, 10 } },
  { "Minyo", 5, { 0, 2, 5, 7, 9 } },
  { "Fifths", 2, { 0, 7 } },
  { "Triad Major", 3, { 0, 4, 7 } },
  { "Triad Minor", 3, { 0, 3, 7 } },
  { "Dorian", 7, { 0, 2, 3, 5, 7, 9, 10 } },
  { "Phrygian", 7, { 0, 1, 3, 5, 7, 8, 10 } },
  { "Lydian", 7, { 0, 2, 4, 6, 7, 9, 11 } },
  { "Mixolydian", 7, { 0, 2, 4, 5, 7, 9, 10 } },
  { "Aeolian", 7, { 0, 2, 3, 5, 7, 8, 10 } },
  { "Locrian", 7, { 0, 1, 3, 5, 6, 8, 10 } },
  { "Blues Minor", 6, { 0, 3, 5, 6, 7, 10 } },
  { "Blues Major", 6, { 0, 2, 3, 4, 7, 9 } },
  { "Romanian", 7, { 0, 2, 3, 6, 7, 9, 10 } },
  { "Whole Tone", 6, { 0, 2, 4, 6, 8, 10 } },
  { "Harmonics", 4, { 0, 4, 7, 10 } },
  { "Hexany", 5, { 0, 4, 5, 7, 8 } },
  { "Diminished", 8, { 0, 2, 3, 5, 6, 8, 9, 11 } }
};
const int scaleCount = sizeof(scales) / sizeof(scales[0]);

void setScale(int number) {
  if (number >= scaleCount) return;
  scale = number;
  if (debug) {
    Serial.print("Scale ");
    Serial.println(scales[scale].name);
  }
}

// The MIDI note a pad plays, or -1 if it falls outside the MIDI range.
// Transpose is the root note: pad 1 plays it, and each next pad is the next
// step of the scale. The original pentatonic is the exception: there transpose
// counts steps in pentatonicTable.
int padNote(int pad) {
  if (scale == SCALE_BLACK_KEYS) {
    int step = pad + transpose;
    return step < pentatonicCount ? pentatonicTable[step] : -1;
  }
  const Scale &s = scales[scale];
  int midiNote = transpose + 12 * (pad / s.length) + s.semitones[pad % s.length];
  return midiNote <= 127 ? midiNote : -1;
}

// Notes above the split point go to channel B, the split note itself and lower
// notes to channel A. A split of 127 is no split.
uint8_t padChannel(int pad) {
  if (split >= 127) return midiChannelA;
  int midiNote = padNote(pad);
  if (midiNote < 0 || midiNote > split) return midiChannelB;  // -1 is above the MIDI range
  return midiChannelA;
}
