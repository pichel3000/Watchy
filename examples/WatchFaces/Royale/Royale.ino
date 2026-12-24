// Watchy Royale - for Watchy v2.0
// A digital watch with an analogue dial, and a clock that sets itself daily.
// Before uploading, copy my_settings.example.h to my_settings.h and fill it in.
//
//   Top left      press: hour alarm on or off
//                 hold: dark or light background
//   Bottom left   the usual Watchy menu
//   Top right     world time: next city to the east
//   Bottom right  world time: next city to the west
//
// The dial always shows home time. Choose the cities in world_cities.h.
//
// The label font comes from Brainwork for Watchy by Frans van Bellen
// (MIT, see LICENSE-Brainwork).

#include "royale.h"

watchySettings makeSettings() {
  watchySettings s;
  s.weatherUpdateInterval = 30; // weather isn't used
  s.ntpServer             = MY_TIME_SERVER;
  s.gmtOffset             = 0;     // replaced after the first sync
  s.vibrateOClock         = false; // decided every minute, see drawWatchFace()
  return s;
}

RoyaleWatch watchy(makeSettings());

void setup() {
  watchy.matchBorder(); // before init(), which starts the screen
  watchy.init();
}

void loop() {}
