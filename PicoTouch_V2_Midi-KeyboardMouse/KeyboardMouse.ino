// USB keyboard and mouse. The computer always sees both next to the MIDI port;
// they only send something in keyboard or mouse mode (CC 28).

const uint8_t REPORT_ID_KEYBOARD = 1;
const uint8_t REPORT_ID_MOUSE = 2;

const uint8_t hidReportDescriptor[] = {
  TUD_HID_REPORT_DESC_KEYBOARD(HID_REPORT_ID(REPORT_ID_KEYBOARD)),
  TUD_HID_REPORT_DESC_MOUSE(HID_REPORT_ID(REPORT_ID_MOUSE))
};

Adafruit_USBD_HID usb_hid;

// What each pad does in mouse mode. The number is the index in touch_pins.
const int PAD_LEFT_BUTTON = 0;
const int PAD_RIGHT_BUTTON = 1;
const int PAD_MIDDLE_BUTTON = 2;
const int PAD_BACK_BUTTON = 3;
const int PAD_FORWARD_BUTTON = 4;
const int PAD_SLOW = 5;  // Hold for a quarter of the speed
const int PAD_FAST = 6;  // Hold for three times the speed
const int PAD_MOVE_LEFT = 7;
const int PAD_MOVE_DOWN = 8;
const int PAD_MOVE_UP = 9;
const int PAD_MOVE_RIGHT = 10;
const int PAD_SCROLL_UP = 11;
const int PAD_SCROLL_DOWN = 12;
const int PAD_SCROLL_LEFT = 13;
const int PAD_SCROLL_RIGHT = 14;

const float SPEED_STEP = 10;         // Pixels per second for each step of CC 30
const float SCROLL_SPEED = 10;       // Scroll steps per second
const uint32_t RAMP_MS = 600;        // Time to reach full speed after touching a pad
const float POT_PIXELS = 0.0125;     // Pixels per pot step (of 4096) for each step of CC 30
const float POT_SCROLL = 1.0 / 64;   // Scroll steps per pot step

// Movement still to be sent to the computer
float moveX, moveY, scrollY, scrollX;

int lastPot[3] = { -1, -1, -1 };

void setupHid() {
  usb_hid.setPollInterval(2);
  usb_hid.setReportDescriptor(hidReportDescriptor, sizeof(hidReportDescriptor));
  usb_hid.begin();
}

void setOutputMode(uint8_t mode) {
  if (mode == outputMode) return;
  // Let go of everything, so no note, key or button hangs after the switch
  for (int i = 0; i < touch_count; i++) {
    padNoteOff(i);
    padDown[i] = false;
  }
  moveX = moveY = scrollY = scrollX = 0;
  outputMode = mode;
}

// CC values stop at 127, but modifier keys have codes 0xE0 - 0xE7.
// Values 120 - 127 stand for those.
uint8_t midiValueToKey(uint8_t value) {
  if (value >= 120) return HID_KEY_CONTROL_LEFT + (value - 120);
  return value;
}

uint8_t keyToMidiValue(uint8_t key) {
  if (key >= HID_KEY_CONTROL_LEFT) return 120 + (key - HID_KEY_CONTROL_LEFT);
  return key;
}

void potToMouse(int pot, int value) {
  int change = lastPot[pot] < 0 ? 0 : value - lastPot[pot];
  lastPot[pot] = value;
  if (outputMode != MODE_MOUSE || !mousePots) return;
  if (pot == 0) moveX += change * POT_PIXELS * mouseSpeed;
  if (pot == 1) moveY -= change * POT_PIXELS * mouseSpeed;
  if (pot == 2) scrollY += change * POT_SCROLL;
}

void updateMouseMovement() {
  static uint32_t lastTime = 0;
  static uint32_t heldTime = 0;
  uint32_t now = millis();
  uint32_t elapsed = now - lastTime;
  lastTime = now;
  if (elapsed > 50) elapsed = 50;  // Do not jump after a pause, such as calibration

  int x = padDown[PAD_MOVE_RIGHT] - padDown[PAD_MOVE_LEFT];
  int y = padDown[PAD_MOVE_DOWN] - padDown[PAD_MOVE_UP];
  if (x == 0 && y == 0) {
    heldTime = 0;
  } else {
    heldTime += elapsed;
    if (heldTime > RAMP_MS) heldTime = RAMP_MS;
    float speed = mouseSpeed * SPEED_STEP * (0.25 + 0.75 * heldTime / RAMP_MS);
    if (padDown[PAD_SLOW]) speed /= 4;
    if (padDown[PAD_FAST]) speed *= 3;
    moveX += x * speed * elapsed / 1000;
    moveY += y * speed * elapsed / 1000;
  }

  float scroll = SCROLL_SPEED * elapsed / 1000;
  scrollY += (padDown[PAD_SCROLL_UP] - padDown[PAD_SCROLL_DOWN]) * scroll;
  scrollX += (padDown[PAD_SCROLL_RIGHT] - padDown[PAD_SCROLL_LEFT]) * scroll;
}

// Take the whole steps out of a movement, as much as fits in one report
int8_t takeSteps(float &movement) {
  int8_t steps = constrain((int)movement, -127, 127);
  movement -= steps;
  return steps;
}

// Sends the held keys if they changed. Returns true if a report was sent.
bool sendKeyboard() {
  static uint8_t lastModifiers = 0;
  static uint8_t lastKeys[6] = { 0 };
  uint8_t modifiers = 0;
  uint8_t keys[6] = { 0 };
  int count = 0;

  if (outputMode == MODE_KEYBOARD) {
    for (int i = 0; i < touch_count; i++) {
      uint8_t key = touch_key[i];
      if (!padDown[i] || key == 0) continue;
      if (key >= HID_KEY_CONTROL_LEFT) modifiers |= 1 << (key - HID_KEY_CONTROL_LEFT);
      else if (count < 6) keys[count++] = key;  // USB keyboards report six keys at once
    }
  }

  if (modifiers == lastModifiers && memcmp(keys, lastKeys, sizeof(keys)) == 0) return false;
  if (!usb_hid.keyboardReport(REPORT_ID_KEYBOARD, modifiers, keys)) return false;
  lastModifiers = modifiers;
  memcpy(lastKeys, keys, sizeof(keys));
  return true;
}

void sendMouse() {
  static uint8_t lastButtons = 0;
  uint8_t buttons = 0;

  if (outputMode == MODE_MOUSE) {
    if (padDown[PAD_LEFT_BUTTON]) buttons |= MOUSE_BUTTON_LEFT;
    if (padDown[PAD_RIGHT_BUTTON]) buttons |= MOUSE_BUTTON_RIGHT;
    if (padDown[PAD_MIDDLE_BUTTON]) buttons |= MOUSE_BUTTON_MIDDLE;
    if (padDown[PAD_BACK_BUTTON]) buttons |= MOUSE_BUTTON_BACKWARD;
    if (padDown[PAD_FORWARD_BUTTON]) buttons |= MOUSE_BUTTON_FORWARD;
  }

  int8_t x = takeSteps(moveX);
  int8_t y = takeSteps(moveY);
  int8_t vertical = takeSteps(scrollY);
  int8_t horizontal = takeSteps(scrollX);
  if (buttons == lastButtons && !x && !y && !vertical && !horizontal) return;
  if (usb_hid.mouseReport(REPORT_ID_MOUSE, buttons, x, y, vertical, horizontal)) lastButtons = buttons;
}

void updateHid() {
  if (outputMode == MODE_MOUSE) updateMouseMovement();
  if (!TinyUSBDevice.mounted() || TinyUSBDevice.suspended()) {
    moveX = moveY = scrollY = scrollX = 0;  // Nobody is listening, do not save it up
    return;
  }
  // Keyboard and mouse share one USB endpoint, which takes one report at a time.
  // Anything not sent now is sent in the next loop.
  if (!usb_hid.ready()) return;
  if (sendKeyboard()) return;
  sendMouse();
}
