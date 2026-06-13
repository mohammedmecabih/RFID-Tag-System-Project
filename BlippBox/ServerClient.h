#ifndef SERVERCLIENT_H
#define SERVERCLIENT_H

#include <Arduino.h>

namespace ServerClient {
  void begin();
  bool postUID(const String& uid);
}

#endif