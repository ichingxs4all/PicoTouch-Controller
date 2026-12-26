// A small read-only USB drive with the control panel page on it.
//
// There is no real disk. When the computer reads a sector, it is made on the
// spot, in this order: boot sector, file table (FAT12), root directory, and
// then the page from PanelPage.cpp. One cluster is one sector.

const uint32_t SECTOR_SIZE = 512;
const uint32_t FAT_SECTOR = 1;
const uint32_t DIRECTORY_SECTOR = 2;
const uint32_t PAGE_SECTOR = 3;
const uint32_t PAGE_SECTORS = 339;  // As many as fit in a file table of one sector
const uint32_t DRIVE_SECTORS = PAGE_SECTOR + PAGE_SECTORS;
const uint32_t FIRST_CLUSTER = 2;  // Clusters are numbered from 2

const uint16_t DRIVE_DATE = ((2026 - 1980) << 9) | (12 << 5) | 26;  // Shown as the date of the page

const char DRIVE_NAME[] = "PICOTOUCH  ";                      // 11 characters
const char PAGE_NAME[] = "PicoTouch control panel.html";
const char PAGE_SHORT_NAME[] = "PICOTO~1HTM";                 // For old systems, 11 characters

Adafruit_USBD_MSC usb_drive;

// The computer sees an empty drive while this is false: until showDrive(), and
// after the user ejects the drive.
volatile bool driveReady = false;

void setupDrive() {
  if (panelPageSize > PAGE_SECTORS * SECTOR_SIZE) return;  // Too big, so no drive
  usb_drive.setID("DIY", "PicoTouch", "1.0");
  usb_drive.setCapacity(DRIVE_SECTORS, SECTOR_SIZE);
  usb_drive.setReadWriteCallback(readDrive, NULL, NULL);
  usb_drive.setWritableCallback(isDriveWritable);
  usb_drive.setReadyCallback(isDriveReady);
  usb_drive.setStartStopCallback(startStopDrive);
  usb_drive.begin();
}

// Call after calibration, because reading the drive could disturb the touch measurements
void showDrive() {
  driveReady = true;
}

bool isDriveWritable() {
  return false;
}

bool isDriveReady() {
  return driveReady;
}

bool startStopDrive(uint8_t powerCondition, bool start, bool loadEject) {
  if (loadEject) driveReady = start;
  return true;
}

int32_t readDrive(uint32_t sector, void *buffer, uint32_t size) {
  uint8_t *bytes = (uint8_t *)buffer;
  for (uint32_t i = 0; i < size / SECTOR_SIZE; i++) makeSector(sector + i, bytes + i * SECTOR_SIZE);
  return size / SECTOR_SIZE * SECTOR_SIZE;
}

void put16(uint8_t *bytes, uint16_t value) {
  bytes[0] = value;
  bytes[1] = value >> 8;
}

void makeSector(uint32_t sector, uint8_t *bytes) {
  memset(bytes, 0, SECTOR_SIZE);
  if (sector == 0) {
    makeBootSector(bytes);
  } else if (sector == FAT_SECTOR) {
    makeFileTable(bytes);
  } else if (sector == DIRECTORY_SECTOR) {
    makeDirectory(bytes);
  } else {
    uint32_t start = (sector - PAGE_SECTOR) * SECTOR_SIZE;
    if (start < panelPageSize) {
      uint32_t left = panelPageSize - start;
      memcpy(bytes, panelPage + start, left < SECTOR_SIZE ? left : SECTOR_SIZE);
    }
  }
}

void makeBootSector(uint8_t *bytes) {
  const uint8_t jump[] = { 0xEB, 0x3C, 0x90 };
  memcpy(bytes, jump, 3);
  memcpy(bytes + 3, "MSDOS5.0", 8);
  put16(bytes + 11, SECTOR_SIZE);
  bytes[13] = 1;                                // Sectors per cluster
  put16(bytes + 14, FAT_SECTOR);                // Sectors before the file table
  bytes[16] = 1;                                // Number of file tables
  put16(bytes + 17, SECTOR_SIZE / 32);          // Entries in the root directory
  put16(bytes + 19, DRIVE_SECTORS);
  bytes[21] = 0xF8;                             // Kind of disk
  put16(bytes + 22, 1);                         // Sectors per file table
  put16(bytes + 24, 1);                         // Sectors per track
  put16(bytes + 26, 1);                         // Heads
  bytes[36] = 0x80;                             // Drive number
  bytes[38] = 0x29;                             // The next three fields are present
  memcpy(bytes + 39, "PTCH", 4);                // Serial number
  memcpy(bytes + 43, DRIVE_NAME, 11);
  memcpy(bytes + 54, "FAT12   ", 8);
  put16(bytes + 510, 0xAA55);
}

// Entries of 12 bits: each cluster of the page points to the next one
void makeFileTable(uint8_t *bytes) {
  uint32_t clusters = (panelPageSize + SECTOR_SIZE - 1) / SECTOR_SIZE;
  setFileTableEntry(bytes, 0, 0xFF8);
  setFileTableEntry(bytes, 1, 0xFFF);
  for (uint32_t i = 0; i < clusters; i++) {
    bool last = (i == clusters - 1);
    setFileTableEntry(bytes, FIRST_CLUSTER + i, last ? 0xFFF : FIRST_CLUSTER + i + 1);
  }
}

void setFileTableEntry(uint8_t *bytes, uint32_t entry, uint16_t value) {
  uint8_t *place = bytes + entry * 3 / 2;
  if (entry % 2 == 0) {
    place[0] = value;
    place[1] = (place[1] & 0xF0) | (value >> 8);
  } else {
    place[0] = (place[0] & 0x0F) | (value << 4);
    place[1] = value >> 4;
  }
}

void makeDirectory(uint8_t *bytes) {
  uint8_t *entry = bytes;
  memcpy(entry, DRIVE_NAME, 11);
  entry[11] = 0x08;  // This entry is the name of the drive
  put16(entry + 24, DRIVE_DATE);
  entry += 32;

  // The long file name comes in parts of 13 characters, last part first
  const uint8_t places[13] = { 1, 3, 5, 7, 9, 14, 16, 18, 20, 22, 24, 28, 30 };
  int length = strlen(PAGE_NAME);
  int parts = (length + 12) / 13;
  uint8_t checksum = 0;
  for (int i = 0; i < 11; i++) checksum = (checksum >> 1) + (checksum << 7) + PAGE_SHORT_NAME[i];
  for (int part = parts; part >= 1; part--) {
    entry[0] = part | (part == parts ? 0x40 : 0);
    entry[11] = 0x0F;  // This entry is part of a long name
    entry[13] = checksum;
    for (int i = 0; i < 13; i++) {
      int position = (part - 1) * 13 + i;
      uint16_t character = 0xFFFF;                       // Unused
      if (position < length) character = PAGE_NAME[position];
      else if (position == length) character = 0;        // End of the name
      put16(entry + places[i], character);
    }
    entry += 32;
  }

  memcpy(entry, PAGE_SHORT_NAME, 11);
  entry[11] = 0x01;  // Read-only file
  put16(entry + 16, DRIVE_DATE);  // Made
  put16(entry + 18, DRIVE_DATE);  // Last opened
  put16(entry + 24, DRIVE_DATE);  // Last changed
  put16(entry + 26, FIRST_CLUSTER);
  put16(entry + 28, panelPageSize & 0xFFFF);
  put16(entry + 30, panelPageSize >> 16);
}
