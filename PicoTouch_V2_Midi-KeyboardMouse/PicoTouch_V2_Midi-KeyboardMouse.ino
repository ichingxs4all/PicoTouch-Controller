#include <Adafruit_TinyUSB.h> // Set USB Stack to Adafruit TinyUSB in Tools menu
#include <MIDI.h> // MIDI Library
#include <EEPROM.h> // Keeps the presets in flash
#include "PanelPage.h" // The control panel page, for the USB drive


// Include the library
#include <Control_Surface.h>

// Create a filtered analog object on pin A0:
FilteredAnalog<12,      // Output precision in bits
               8,       // The amount of filtering
               uint32_t // The integer type for the calculations
               >
  analog0 = A0;


// Create a filtered analog object on pin A0:
FilteredAnalog<12,      // Output precision in bits
               8,       // The amount of filtering
               uint32_t // The integer type for the calculations
               >
  analog1 = A1;



// Create a filtered analog object on pin A0:
FilteredAnalog<12,      // Output precision in bits
               8,       // The amount of filtering
               uint32_t // The integer type for the calculations
               >
  analog2 = A2;



#include "TouchyTouch.h"

const int touch_pins[] = { 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22 };
int touch_velocity[] = { 100,100,100,100,100,100,100,100,100,100,100,100,100,100, 100,100,100,100,100,100,100};
int touch_threshold[]={ 1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000,1000, 1000,1000,1000,1000,1000,1000,1000};

// Key sent by each pad in keyboard mode, as a USB HID key code (0 = no key).
// These are key positions, so the letter you get follows the computer's keyboard layout.
uint8_t touch_key[] = {
  HID_KEY_1, HID_KEY_2, HID_KEY_3, HID_KEY_4, HID_KEY_5, HID_KEY_6, HID_KEY_7,
  HID_KEY_8, HID_KEY_9, HID_KEY_0, HID_KEY_A, HID_KEY_B, HID_KEY_C, HID_KEY_D,
  HID_KEY_E, HID_KEY_F, HID_KEY_G, HID_KEY_H, HID_KEY_I, HID_KEY_J, HID_KEY_K
};

const int touch_count = sizeof(touch_pins) / sizeof(int);

static_assert(sizeof(touch_key) == touch_count, "touch_key needs one entry per pad");

TouchyTouch touches[touch_count];

// USB MIDI object
Adafruit_USBD_MIDI usb_midi;

// Create a new instance of the Arduino MIDI Library,
// and attach usb_midi as the transport.
MIDI_CREATE_INSTANCE(Adafruit_USBD_MIDI, usb_midi, usbMIDI);
MIDI_CREATE_INSTANCE(HardwareSerial, Serial1, MIDI);

const int pentatonicCount = 54;
const uint16_t pentatonicTable[pentatonicCount] = { 0,1,3,6,8,10,13,15,18,20,22,25,27,30,32,34,37,39,42,44,46,49,51,54,56,58,61,63,66,68,70,73,75,78,80,82,85,87,90,92,94,97,99,102,104,106,109,111,114,116,118,121,123,126 };

u_int8_t midiChannelA = 1;  //The channel we send MIDI messages to
u_int8_t midiChannelB = 2;  //The channel we send MIDI messages to

const u_int8_t controlChannel = 16; //The MIDI channel we are listing on for commands

const int settingsRequestCC = 32;  // Value 1 asks for all settings
const int firstKeyCC = 40;         // CC 40 - 60 set the key for pads 1 - 21
int currentPreset = 0;             // Preset last loaded or saved, 0 = none
int nextSetting = -1;              // Next setting to report, -1 = not reporting

bool debug = false;

u_int8_t channel,note;

u_int8_t transpose = 24;

int scale = 1 ; //Defaults to pentatonic, 0 = chromatic, see Scales.ino for the others

bool calibrated = 0;

int controlNo1 = 10;
int controlNo2 = 11;
int controlNo3 = 12;

int cctNo = 14;

int split = 127;

bool enablePot0 = false;
bool enablePot1 = false;
bool enablePot2 = false;

bool aftEnable = false;
bool cctEnable = false;
bool noteEnable = true;

int lastAftertouch;

// What the pads do (CC 28)
const uint8_t MODE_MIDI = 0;
const uint8_t MODE_KEYBOARD = 1;
const uint8_t MODE_MOUSE = 2;
uint8_t outputMode = MODE_MIDI;  // Always the mode at power-up

// Only the control panel may switch to keyboard or mouse mode (CC 28) or save a
// preset (CC 35), so that stray MIDI cannot start typing or overwrite a preset.
// Over USB it sends these two control changes right before the CC.
// Going back to MIDI mode needs no unlock.
const int unlockCC1 = 33;
const int unlockValue1 = 80;
const int unlockCC2 = 34;
const int unlockValue2 = 84;
bool unlocked = false;

bool midiWithHid = false;  // CC 29: pads also send MIDI in keyboard and mouse mode
uint8_t mouseSpeed = 40;   // CC 30: pointer speed, 1 - 127
bool mousePots = true;     // CC 31: pots move the pointer and scroll in mouse mode

// The note each pad is sounding (-1 = none), so that the matching note off is
// sent even if transpose, scale or mode changes while the pad is held
int heldNote[touch_count];
uint8_t heldChannel[touch_count];

bool padDown[touch_count];  // Pads held in keyboard or mouse mode

void setup() {

  setupHid();  // First, so the computer sees the keyboard and mouse when it connects

   // Select the correct ADC resolution
  FilteredAnalog<>::setupADC();
  analog0.resetToCurrentValue();
  analog1.resetToCurrentValue();
  analog2.resetToCurrentValue();

  if(debug){
  Serial.begin(115200);
  Serial.println("PicoTouch");
  }

  MIDI.setHandleNoteOn(handleNoteOn);  // Put only the name of the function
  usbMIDI.setHandleNoteOn(handleNoteOn);

  MIDI.setHandleControlChange(handleControlChange);
  usbMIDI.setHandleControlChange(handleUsbControlChange);

    // Do the same for NoteOffs
  MIDI.setHandleNoteOff(handleNoteOff);
  usbMIDI.setHandleNoteOff(handleNoteOff);

    // Initialize MIDI, and listen to all MIDI channels
  // This will also call usb_midi's begin()
  MIDI.begin(MIDI_CHANNEL_OMNI);
  usbMIDI.begin(MIDI_CHANNEL_OMNI);

  setupPresets();  // After MIDI.begin(), which resets the thru setting

  setupDrive();

  // If the computer connected before all USB interfaces were added, reconnect
  if (TinyUSBDevice.mounted()) {
    TinyUSBDevice.detach();
    delay(10);
    TinyUSBDevice.attach();
  }

  pinMode(LED_BUILTIN, OUTPUT);

  for (int i = 0; i < touch_count; i++) {
    touches[i].begin( touch_pins[i] );
    heldNote[i] = -1;
  }
  delay(2000);
  doCalibrate();
  calibrated = 1;
  showDrive();
  
}

void loop() {
  if(BOOTSEL) doCalibrate();
  bool pot0Moved = analog0.update();
  if(pot0Moved) potToMouse(0, analog0.getValue());
  if(pot0Moved && enablePot0 && potsSendMidi()){
    if(debug){
      Serial.print("Pot 0 value = ");
      Serial.println(map(analog0.getValue(),0, 4095,0,127));
    }
    MIDI.sendControlChange(controlNo1, map(analog0.getValue(),0, 4095,0,127), midiChannelA);
    usbMIDI.sendControlChange(controlNo1, map(analog0.getValue(),0, 4095,0,127), midiChannelA);
  }
  bool pot1Moved = analog1.update();
  if(pot1Moved) potToMouse(1, analog1.getValue());
  if(pot1Moved && enablePot1 && potsSendMidi()){
    if(debug){
      Serial.print("Pot 1 value = ");
      Serial.println(map(analog1.getValue(),0, 4095,0,127));
    }
    MIDI.sendControlChange(controlNo2, map(analog1.getValue(),0, 4095,0,127), midiChannelA);
    usbMIDI.sendControlChange(controlNo2, map(analog1.getValue(),0, 4095,0,127), midiChannelA);
  }
  bool pot2Moved = analog2.update();
  if(pot2Moved) potToMouse(2, analog2.getValue());
  if(pot2Moved && enablePot2 && potsSendMidi()){
    if(debug){
      Serial.print("Pot 2 value = ");
      Serial.println(map(analog2.getValue(),0, 4095,0,127));
    }
    MIDI.sendControlChange(controlNo3, map(analog2.getValue(),0, 4095,0,127), midiChannelA);
    usbMIDI.sendControlChange(controlNo3, map(analog2.getValue(),0, 4095,0,127), midiChannelA);
  }

  for ( int i = 0; i < touch_count; i++) {
    touches[i].update();
    if(touches[i].touched() && padsSendMidi()){
      int touchval = touches[i].raw_value / 75;
      if (touchval > 127) touchval = 127;
      if (touchval!=lastAftertouch){
        channel = padChannel(i);
        if(aftEnable){
          MIDI.sendAfterTouch(touchval,channel);
          usbMIDI.sendAfterTouch(touchval,channel);
        }
        if(cctEnable){
          MIDI.sendControlChange(cctNo, touchval, channel);
          usbMIDI.sendControlChange(cctNo, touchval, channel);
        }
        lastAftertouch = touchval;
        delay(10);
      }
    }

    if ( touches[i].pressed() ) {
      touch_velocity[i]= constrain(touches[i].raw_value - touches[i].threshold, 1, 127);
      if(outputMode != MODE_MIDI) padDown[i] = true;
      if(noteEnable && padsSendMidi()) padNoteOn(i);
      digitalWrite(LED_BUILTIN, HIGH);
    }

    if ( touches[i].released() ) {
      padDown[i] = false;
      padNoteOff(i);
      digitalWrite(LED_BUILTIN, LOW);
    }

  }
  updateHid();
  sendSettings();
  updatePresets();
  MIDI.read(); // read and discard any incoming MIDI messages
  usbMIDI.read();
  delay(5);
}

// Pads send MIDI in MIDI mode, and in the other modes only when CC 29 is on
bool padsSendMidi() {
  return outputMode == MODE_MIDI || midiWithHid;
}

// Pots send MIDI unless they are moving the mouse pointer
bool potsSendMidi() {
  return !(outputMode == MODE_MOUSE && mousePots) || midiWithHid;
}

void padNoteOn(int pad) {
  int midiNote = padNote(pad);
  if (midiNote < 0) return;  // Outside the MIDI range
  note = midiNote;
  channel = padChannel(pad);
  if(debug) {
    Serial.print("Note On ");
    Serial.print(note);
    Serial.print(" on channel ");
    Serial.println(channel);
  }
  MIDI.sendNoteOn(note, touch_velocity[pad], channel);
  usbMIDI.sendNoteOn(note, touch_velocity[pad], channel);
  heldNote[pad] = note;
  heldChannel[pad] = channel;
}

void padNoteOff(int pad) {
  if (heldNote[pad] < 0) return;
  if(debug) {
    Serial.print("Note Off ");
    Serial.print(heldNote[pad]);
    Serial.print(" on channel ");
    Serial.println(heldChannel[pad]);
  }
  MIDI.sendNoteOff(heldNote[pad], 0, heldChannel[pad]);
  usbMIDI.sendNoteOff(heldNote[pad], 0, heldChannel[pad]);
  heldNote[pad] = -1;
}

void doCalibrate(){
  for (int i = 0; i < touch_count; i++) {
            digitalWrite(LED_BUILTIN, HIGH);
            touches[i].recalibrate();
            touch_threshold[i] = touches[i].threshold;
            if(debug)Serial.println(touch_threshold[i]);
          }
          if(debug)Serial.println("Calibrated");
          delay(1000);
          digitalWrite(LED_BUILTIN, LOW);
}
