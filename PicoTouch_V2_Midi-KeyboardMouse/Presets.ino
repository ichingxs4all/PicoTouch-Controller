// Eight presets in flash memory, using the EEPROM library.
// CC 35 saves a preset, CC 36 loads one, CC 37 restores the factory defaults.
// The mode (MIDI, keyboard or mouse) is never stored: the PicoTouch always
// starts in MIDI mode.

const int presetCount = 8;

// Change this when the layout of Settings changes. Presets saved in another
// layout are then ignored instead of misread.
const uint8_t PRESET_LAYOUT = 1;

// How long to wait before writing a new startup preset to flash. Stepping
// through several presets then costs one write.
const uint32_t STARTUP_WRITE_DELAY = 2000;

// Everything that can be set by MIDI, except the mode
struct Settings {
  uint8_t debugOn, splitPoint, channelA, channelB, scaleNumber, transposeBy, thru;
  uint8_t pot0On, pot1On, pot2On, pot0CC, pot1CC, pot2CC;
  uint8_t aftertouchOn, touchCCOn, notesOn, touchCC;
  uint8_t hidMidiOn, pointerSpeed, mousePotsOn;
  uint8_t keys[touch_count];

  // Copy the current settings into this
  void capture() {
    debugOn = debug;
    splitPoint = split;
    channelA = midiChannelA;
    channelB = midiChannelB;
    scaleNumber = scale;
    transposeBy = transpose;
    thru = MIDI.getThruState();
    pot0On = enablePot0;
    pot1On = enablePot1;
    pot2On = enablePot2;
    pot0CC = controlNo1;
    pot1CC = controlNo2;
    pot2CC = controlNo3;
    aftertouchOn = aftEnable;
    touchCCOn = cctEnable;
    notesOn = noteEnable;
    touchCC = cctNo;
    hidMidiOn = midiWithHid;
    pointerSpeed = mouseSpeed;
    mousePotsOn = mousePots;
    memcpy(keys, touch_key, sizeof(keys));
  }

  // Make these the current settings
  void apply() const {
    debug = debugOn;
    split = splitPoint;
    midiChannelA = channelA;
    midiChannelB = channelB;
    scale = scaleNumber;
    transpose = transposeBy;
    if (thru) MIDI.turnThruOn();
    else MIDI.turnThruOff();
    enablePot0 = pot0On;
    enablePot1 = pot1On;
    enablePot2 = pot2On;
    controlNo1 = pot0CC;
    controlNo2 = pot1CC;
    controlNo3 = pot2CC;
    aftEnable = aftertouchOn;
    cctEnable = touchCCOn;
    noteEnable = notesOn;
    cctNo = touchCC;
    midiWithHid = hidMidiOn;
    mouseSpeed = pointerSpeed;
    mousePots = mousePotsOn;
    memcpy(touch_key, keys, sizeof(keys));
  }
};

// What is kept in flash. Only single bytes, so there are no gaps in it.
struct PresetMemory {
  uint8_t layout;
  uint8_t startupPreset;  // Loaded at power-up, 0 = factory defaults
  uint8_t filled;         // One bit per preset
  Settings presets[presetCount];
  uint8_t checksum;

  uint8_t calculateChecksum() const {
    const uint8_t *bytes = (const uint8_t *)this;
    uint8_t sum = 0x5A;  // So that memory full of zeros is not valid
    for (size_t i = 0; i < offsetof(PresetMemory, checksum); i++) sum = sum * 31 + bytes[i];
    return sum;
  }

  bool isValid() const {
    return layout == PRESET_LAYOUT && startupPreset <= presetCount && checksum == calculateChecksum();
  }
};
static_assert(sizeof(PresetMemory) <= 4096, "The EEPROM library stores at most 4096 bytes");

PresetMemory presetMemory;
Settings factorySettings;
bool startupChanged = false;
uint32_t startupChangedTime;

// Call after MIDI.begin(), while all settings still have their initial values
void setupPresets() {
  factorySettings.capture();
  readPresetMemory();
  if (isPresetFilled(presetMemory.startupPreset)) {
    currentPreset = presetMemory.startupPreset;
    presetMemory.presets[currentPreset - 1].apply();
  }
}

void readPresetMemory() {
  EEPROM.begin(sizeof(PresetMemory));  // Reads the flash, also when called again
  EEPROM.get(0, presetMemory);
  if (!presetMemory.isValid()) {  // Never used, or damaged
    memset(&presetMemory, 0, sizeof(presetMemory));
    presetMemory.layout = PRESET_LAYOUT;
  }
}

// One bit per preset
uint8_t filledPresets() {
  return presetMemory.filled;
}

bool isPresetFilled(int number) {
  return number >= 1 && number <= presetCount && (presetMemory.filled & (1 << (number - 1)));
}

// Everything stops while the flash is written, usually for less than 0.1 second
void writePresetMemory() {
  presetMemory.checksum = presetMemory.calculateChecksum();
  EEPROM.put(0, presetMemory);
  EEPROM.commit();
  readPresetMemory();  // So that the settings report shows what is really stored
  startupChanged = false;
}

void setStartupPreset(int number) {
  currentPreset = number;
  if (presetMemory.startupPreset == number) return;
  presetMemory.startupPreset = number;
  startupChanged = true;
  startupChangedTime = millis();
}

void savePreset(int number) {
  if (number < 1 || number > presetCount) return;
  presetMemory.presets[number - 1].capture();
  presetMemory.filled |= 1 << (number - 1);
  presetMemory.startupPreset = number;
  writePresetMemory();
  currentPreset = presetMemory.startupPreset;  // 0 if writing failed
  if (debug && currentPreset == number) {
    Serial.print("Saved preset ");
    Serial.println(number);
  }
}

void loadPreset(int number) {
  if (!isPresetFilled(number)) return;
  presetMemory.presets[number - 1].apply();
  setStartupPreset(number);
  if (debug) {
    Serial.print("Loaded preset ");
    Serial.println(number);
  }
}

// Back to the original settings and MIDI mode. The presets stay.
void restoreFactoryDefaults() {
  setOutputMode(MODE_MIDI);
  factorySettings.apply();
  setStartupPreset(0);
}

// Called from the loop
void updatePresets() {
  if (startupChanged && millis() - startupChangedTime >= STARTUP_WRITE_DELAY) writePresetMemory();
}
