// MultiFace - for Watchy v2.0
// Ten screens in one, with a clock that sets itself from the internet daily.
// Before uploading, copy my_settings.example.h to my_settings.h and fill it in.
//
//   Up / Down (right side)  previous / next screen
//   Back (top left)         light or dark version
//   Menu (bottom left)      the usual Watchy menu
//
// Built on Brainwork for Watchy by Frans van Bellen (MIT, see LICENSE-Brainwork)
// https://github.com/BraininaBowl/Brainwork-for-Watchy

#include "main.h"

watchySettings makeSettings() {
  watchySettings s;
  s.weatherUpdateInterval = 30; // weather isn't used
  s.ntpServer             = MY_TIME_SERVER;
  s.gmtOffset             = 0; // replaced after the first sync
  s.vibrateOClock         = false;
  return s;
}

WatchyBrain watchy(makeSettings());

void setup() { watchy.init(); }

void loop() {}
