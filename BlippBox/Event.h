#ifndef EVENT_H
#define EVENT_H

#include <Arduino.h>

/*
  Representerar en händelse i systemet.
  Används för att samla data i ett gemensamt format.
*/
class Event {
public:
  String uid;                 // Kortets identifierare
  unsigned long timestamp;    // Tidpunkt för händelsen

  // Skapar ett event baserat på UID och aktuell tid
  Event(String uid);
};

#endif