#ifndef MAIN_H
#define MAIN_H

#include <Watchy.h>
#include <time.h>

#if __has_include("my_settings.h")
#include "my_settings.h"
#else
#error "Copy my_settings.example.h to my_settings.h, then fill in your details"
#endif

#ifndef MY_TIMEZONE
#error "Open my_settings.h and remove the // in front of your time zone"
#endif

#include "brain_vis.h"
#include "my_art.h"

enum Face { BRUTUS, BAHN, MAZE, REDUB, NOVEL, HOBBIT, WORDS, ROMAN, ROYALE, STATUS, FACE_COUNT };

RTC_DATA_ATTR int face = ROMAN; // the one shown after an upload or reset
RTC_DATA_ATTR int variant_now[FACE_COUNT] = {0};
const int VARIANTS[FACE_COUNT] = {2, 2, 2, 2, 3, 1, 2, 2, 2, 2};

class WatchyBrain : public Watchy {
public:
  explicit WatchyBrain(const watchySettings &s) : Watchy(s) {}
  void drawWatchFace() override;
  void handleButtonPress() override;

private:
  void drawWrapText(String text);
  void drawCentered(String text, int y2);
  void drawBrutus(int variant, float batt);
  void drawBahn(int variant, float batt);
  void drawMaze(int variant, float batt);
  void drawRedub(int variant, float batt);
  void drawNovel(int variant, float batt);
  void drawHobbit(int variant, float batt);
  void drawWords(int variant);
  void drawRoman(int variant);
  void drawRoyale(int variant);
  void drawStatus(int variant);

  // time_sync.h
  bool syncIsDue();
  void syncClock();
  bool joinWifi();
  bool fetchTime();
  const char *statusText(char *line, size_t size);
};

// Brainwork watchfaces
#include "brutus.h"
#include "bahn.h"
#include "maze.h"
#include "redub.h"
#include "novel.h"
#include "hobbit.h"
// Our own
#include "words.h"
#include "roman.h"
#include "royale.h"
#include "time_sync.h"
#include "status.h"

void WatchyBrain::handleButtonPress() {
  if (guiState == WATCHFACE_STATE) {
    uint64_t pressed = esp_sleep_get_ext1_wakeup_status();
    bool changed = true;
    if (pressed & UP_BTN_MASK) {
      face = (face + FACE_COUNT - 1) % FACE_COUNT;
    } else if (pressed & DOWN_BTN_MASK) {
      face = (face + 1) % FACE_COUNT;
    } else if (pressed & BACK_BTN_MASK) {
      variant_now[face] = (variant_now[face] + 1) % VARIANTS[face];
    } else {
      changed = false;
    }
    if (changed) {
      RTC.read(currentTime);
      showWatchFace(true);
      return;
    }
  }
  Watchy::handleButtonPress();
}

void WatchyBrain::drawWatchFace() {
  if (syncIsDue()) {
    syncClock();
    RTC.read(currentTime); // show the corrected time straight away
  }

  if (currentTime.Hour == 0 && currentTime.Minute == 0) {
    sensor.resetStepCounter();
  }

  float batt = getBatteryVoltage() - 3.3;
  if (batt > 1) { batt = 1; } else if (batt < 0) { batt = 0; }

  int variant = variant_now[face];
  display.setTextWrap(false);
  switch (face) {
  case BRUTUS: drawBrutus(variant, batt); break;
  case BAHN:   drawBahn(variant, batt); break;
  case MAZE:   drawMaze(variant, batt); break;
  case REDUB:  drawRedub(variant, batt); break;
  case NOVEL:  drawNovel(variant, batt); break;
  case HOBBIT: drawHobbit(variant, batt); break;
  case WORDS:  drawWords(variant); break;
  case ROMAN:  drawRoman(variant); break;
  case ROYALE: drawRoyale(variant); break;
  default:     drawStatus(variant); break;
  }
}

#endif
