#ifndef RFID_MANAGER_H
#define RFID_MANAGER_H

#include <Arduino.h>

namespace RFIDManager {
  bool begin();
  bool readUID(String &uidOut);
}
#endif