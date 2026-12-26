void handleNoteOn(byte channel, byte pitch, byte velocity) {
  // Do whatever you want when a note is pressed.

  // Try to keep your callbacks short (no delays ect)
  // otherwise it would slow down the loop() and have a bad impact
  // on real-time performance.
}

void handleNoteOff(byte channel, byte pitch, byte velocity) {
  // Do something when the note is released.
  // Note that NoteOn messages with 0 velocity are interpreted as NoteOffs.
}

// Control changes from USB. Watches for the unlock sequence of the control panel:
// both unlock messages in order, directly followed by the CC to unlock.
void handleUsbControlChange(byte channel, byte number, byte value) {
  static int unlockStep = 0;  // 1 = first unlock message seen, 2 = both seen
  if (channel == controlChannel) {
    unlocked = (unlockStep == 2);
    if (number == unlockCC1 && value == unlockValue1) unlockStep = 1;
    else if (unlockStep == 1 && number == unlockCC2 && value == unlockValue2) unlockStep = 2;
    else unlockStep = 0;
  }
  handleControlChange(channel, number, value);
  unlocked = false;  // Only for this message, never for the serial MIDI input
}

void handleControlChange(byte channel, byte number, byte value) {
  if (channel == controlChannel) {
    digitalWrite(LED_BUILTIN, HIGH);
    switch (number) {
      
      case 13:  //debug on - off
        debug = value;
        if(debug) Serial.println("Debug ON");
        break;

      case 14:  //split point
        split = value;
        if (split > 127) split = 127;
        if (debug) {
          Serial.print("Split = ");
          Serial.println(split);
        }
        break;
      
      case 16:  //scale, see Scales.ino
        setScale(value);
        break;

      case 17:  //transpose
        transpose = value;
        if (transpose > 106) transpose = 106;
        if (debug) {
          Serial.print("Transpose = ");
          Serial.println(transpose);
        }
        break;

      case 18:  //Set MIDI out channel
        midiChannelA = value;
        if (midiChannelA > 15) midiChannelA = 15;
        if (debug) {
          Serial.print("MIDI Channel A = ");
          Serial.println(midiChannelA);
        }
        break;

        case 15:  //Set MIDI out channel
        midiChannelB = value;
        if (midiChannelB > 15) midiChannelB = 15;
        if (debug) {
          Serial.print("MIDI Channel B = ");
          Serial.println(midiChannelB);
        }
        break;

      case 19:  //Recalibratie Touch pins
        if (value == 1 && calibrated == 0) {
          doCalibrate();
          calibrated = 1;
        }
        if (value == 0 && calibrated == 1) calibrated = 0;
        digitalWrite(LED_BUILTIN, LOW);
        break;

      case 20:  //MIDI Thru on - off
        if (value == 0) {
          MIDI.turnThruOff();
          if (debug) Serial.println("MIDI Thru OFF");
        }
        if (value == 1) {
          MIDI.turnThruOn();
          if (debug) Serial.println("MIDI Thru ON ");
        }
        break;

      case 21:  //set controller no.
        if (value == 0) {
          if (debug) Serial.println("POT 0 OFF");
          enablePot0 = false;
        }
        if (value > 0 && value <= 127) {
          controlNo1 = value;
          enablePot0 = true;
          if (debug) {
            Serial.print("POT 0 CC No = ");
            Serial.println(value);
          }
        }
        break;
      case 22:  //set controller no.
        if (value == 0) {
          if (debug) Serial.println("POT 1 OFF");
          enablePot1 = false;
        }
        if (value > 0 && value <= 127) {
          controlNo2 = value;
          enablePot1 = true;
          if (debug) {
            Serial.print("POT 1 CC No = ");
            Serial.println(value);
          }
        }
        break;
      case 23:  //set controller no.
        if (value == 0) {
          if (debug) Serial.println("POT 2 OFF");
          enablePot2 = false;
        }
        if (value > 0 && value <= 127) {
          controlNo3 = value;
          enablePot2 = true;
          if (debug) {
            Serial.print("POT 2 CC No = ");
            Serial.println(value);
          }
        }
        break;

      case 24:  //AfterTouch on / off
        if (value == 0) {
          if (debug) Serial.println("AfterTouch OFF");
          aftEnable = false;
        }
        if (value == 1) {
          aftEnable = true;
          if (debug) {
            Serial.println("AfterTouch ON");
          }
        }
        break;

      case 25:  //Control Change Touch on / off
        if (value == 0) {
          if (debug) Serial.println("Control Change Touch OFF");
          cctEnable = false;
        }
        if (value == 1) {
          cctEnable = true;
          if (debug) {
            Serial.println("Control Change Touch ON ");
          }
        }
        break;

      case 26:  //Note Touch on / off
        if (value == 0) {
          if (debug) Serial.println("Note Touch OFF");
          noteEnable = false;
        }
        if (value == 1) {
          noteEnable = true;
          if (debug) {
            Serial.println("Note Touch ON");
          }
        }
        break;

      case 27:  //set controller no.
        if (value == 0) {
          if (debug) Serial.println("Control Change Touch Off");
          cctEnable = false;
        }
        if (value > 0 && value <= 127) {
          cctNo = value;
          cctEnable = true;
          if (debug) {
            Serial.print("Control Change Touch No = ");
            Serial.println(value);
          }
        }
        break;

      case 28:  //Pads: 0 = MIDI, 1 = keyboard, 2 = mouse
        if (value == MODE_MIDI || (value <= MODE_MOUSE && unlocked)) {
          setOutputMode(value);
          if (debug) {
            Serial.print("Mode = ");
            Serial.println(outputMode);
          }
        }
        break;

      case 29:  //Pads also send MIDI in keyboard and mouse mode on / off
        if (value <= 1) midiWithHid = value;
        if (debug) Serial.println(midiWithHid ? "MIDI with keyboard/mouse ON" : "MIDI with keyboard/mouse OFF");
        break;

      case 30:  //Mouse pointer speed
        if (value > 0) mouseSpeed = value;
        if (debug) {
          Serial.print("Mouse speed = ");
          Serial.println(mouseSpeed);
        }
        break;

      case 31:  //Pots move the mouse on / off
        if (value <= 1) mousePots = value;
        if (debug) Serial.println(mousePots ? "Mouse pots ON" : "Mouse pots OFF");
        break;

      case settingsRequestCC:  //Report all settings over USB
        if (value == 1) nextSetting = 0;
        break;

      case 35:  //Save preset 1 - 8, only from the control panel
        if (unlocked) savePreset(value);
        nextSetting = 0;  // Report the settings, also after a refusal
        break;

      case 36:  //Load preset 1 - 8
        loadPreset(value);
        nextSetting = 0;
        break;

      case 37:  //Factory defaults
        if (value == 1) {
          restoreFactoryDefaults();
          nextSetting = 0;
        }
        break;

      default:
        if (number >= firstKeyCC && number < firstKeyCC + touch_count) {  //Key for one pad
          touch_key[number - firstKeyCC] = midiValueToKey(value);
          if (debug) {
            Serial.print("Key for pad ");
            Serial.print(number - firstKeyCC + 1);
            Serial.print(" = ");
            Serial.println(touch_key[number - firstKeyCC]);
          }
        }
        break;
    }
  }
  delay(10);
  digitalWrite(LED_BUILTIN, LOW);
}

// The current value of a setting, or -1 if there is none with this CC number
int settingValue(int number) {
  switch (number) {
    case 13: return debug;
    case 14: return split;
    case 15: return midiChannelB;
    case 16: return scale;
    case 17: return transpose;
    case 18: return midiChannelA;
    case 20: return MIDI.getThruState();
    case 21: return enablePot0 ? controlNo1 : 0;
    case 22: return enablePot1 ? controlNo2 : 0;
    case 23: return enablePot2 ? controlNo3 : 0;
    case 24: return aftEnable;
    case 25: return cctEnable;
    case 26: return noteEnable;
    case 27: return cctEnable ? cctNo : 0;
    case 28: return outputMode;
    case 29: return midiWithHid;
    case 30: return mouseSpeed;
    case 31: return mousePots;
    case 36: return currentPreset;
    case 38: return filledPresets() & 0x0F;  // Presets 1 - 4 that are filled
    case 39: return filledPresets() >> 4;      // Presets 5 - 8 that are filled
  }
  if (number >= firstKeyCC && number < firstKeyCC + touch_count) {
    return keyToMidiValue(touch_key[number - firstKeyCC]);
  }
  return -1;
}

// After a request or a preset command, send the settings a few at a time so the USB buffer never
// fills up. The request CC with value 0 marks the end.
void sendSettings() {
  if (nextSetting < 0) return;
  int sent = 0;
  while (sent < 4 && nextSetting < firstKeyCC + touch_count) {
    int value = settingValue(nextSetting);
    if (value >= 0) {
      usbMIDI.sendControlChange(nextSetting, value, controlChannel);
      sent++;
    }
    nextSetting++;
  }
  if (nextSetting >= firstKeyCC + touch_count) {
    usbMIDI.sendControlChange(settingsRequestCC, 0, controlChannel);
    nextSetting = -1;
  }
}
