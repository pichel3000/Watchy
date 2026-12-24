#ifndef ROYALE_H
#define ROYALE_H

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

// Older copies of my_settings.h don't have this yet
#ifndef MY_HOME_CODE
#define MY_HOME_CODE "HOME"
#endif

#include "art.h"
#include "world_cities.h"

// ---- Things to adjust ----
const bool DARK_BACKGROUND  = true;  // black around the panels
const bool INVERT_ALL       = false; // swaps black and white everywhere
const int  GHOST_SEGMENTS   = 2;     // 0 off, 1 faintest, 2 light, 3 stronger
const int  WORN_MINUTES     = 5;     // buzz only if the watch moved this recently
const int  MOTION_THRESHOLD = 50;    // 1024 = 1 g; raise it if it buzzes on a table

const int  CITY_MINUTES     = 2;     // back to home time after this long

const uint16_t PAPER = INVERT_ALL ? GxEPD_BLACK : GxEPD_WHITE;
const uint16_t INK   = INVERT_ALL ? GxEPD_WHITE : GxEPD_BLACK;

// Kept while the watch sleeps between minutes, but not through a reset
RTC_DATA_ATTR bool    hourAlarmOn       = false;
RTC_DATA_ATTR uint8_t minutesSinceMoved = 255; // 255 = not since the last reset
RTC_DATA_ATTR int16_t lastPosition[3]   = {0, 0, 0};
RTC_DATA_ATTR uint8_t lastCheckedMinute = 255;

const int8_t HOME_CITY = -1;
RTC_DATA_ATTR int8_t  shownCity         = HOME_CITY; // or a place in worldCities
RTC_DATA_ATTR uint8_t cityMinutesLeft   = 0;

class RoyaleWatch : public Watchy {
public:
  explicit RoyaleWatch(const watchySettings &s) : Watchy(s) {}
  void drawWatchFace() override;
  void handleButtonPress() override;

private:
  void everyMinute();
  void checkMotion();
  void drawLabel(const char *text, int middle, int baseline, int tighten = 0);
  void drawDial(int hour, int minute);
  void drawMap();
  void drawStatusPanel();
  void drawDigit(int digit, int x, int baseline);
  void drawTime(int hour, int minute);

  // world_time.h
  const char *shownRule();
  void stepCity(int direction);
  struct tm shownTime();

  // time_sync.h
  bool lastSyncWorked();
  bool syncIsDue();
  void syncClock();
  bool joinWifi();
  bool fetchTime();
};

#include "time_sync.h"
#include "world_time.h"
#include "drawing.h"

void RoyaleWatch::handleButtonPress() {
  if (guiState == WATCHFACE_STATE) {
    uint64_t pressed = esp_sleep_get_ext1_wakeup_status();
    if (pressed & BACK_BTN_MASK) {
      hourAlarmOn = !hourAlarmOn;
      RTC.read(currentTime);
      showWatchFace(true);
      return;
    }
    if (pressed & (UP_BTN_MASK | DOWN_BTN_MASK)) {
      RTC.read(currentTime);
      stepCity(pressed & UP_BTN_MASK ? 1 : -1);
      showWatchFace(true);
      return;
    }
  }
  Watchy::handleButtonPress();
}

void RoyaleWatch::everyMinute() {
  if (currentTime.Minute == lastCheckedMinute) return; // a redraw, not a new minute
  lastCheckedMinute = currentTime.Minute;
  if (cityMinutesLeft > 0 && --cityMinutesLeft == 0) shownCity = HOME_CITY;
  checkMotion();
}

// Compares the watch's position with a minute ago. On a wrist it is never quite
// the same twice; on a table it is.
void RoyaleWatch::checkMotion() {
  if (minutesSinceMoved < 255) minutesSinceMoved++;

  Accel now;
  if (!sensor.getAccel(now)) return;
  const int16_t position[3] = {now.x, now.y, now.z};
  bool moved = false;
  for (int i = 0; i < 3; i++) {
    if (abs(position[i] - lastPosition[i]) > MOTION_THRESHOLD) moved = true;
    lastPosition[i] = position[i];
  }
  if (moved) minutesSinceMoved = 0;
}

void RoyaleWatch::drawWatchFace() {
  if (syncIsDue()) {
    syncClock();
    RTC.read(currentTime); // show the corrected time straight away
  }
  everyMinute();

  // The library buzzes on the hour, after drawing, when this is true.
  settings.vibrateOClock = hourAlarmOn && minutesSinceMoved < WORN_MINUTES;

  display.fillScreen(PAPER);
  display.setTextWrap(false);
  display.setTextColor(INK);
  display.drawBitmap(0, 0, DARK_BACKGROUND ? royale_background_dark : royale_background,
                     200, 200, PAPER, INK);
  drawDial(currentTime.Hour, currentTime.Minute); // always home time
  drawMap();
  drawStatusPanel();

  const struct tm shown = shownTime();
  char text[24];
  snprintf(text, sizeof(text), "%s", dayShortStr(shown.tm_wday + 1));
  for (char *c = text; *c; c++) *c = toupper(*c);
  drawLabel(text, 122, 125);
  snprintf(text, sizeof(text), "%d-%d", shown.tm_mday, shown.tm_mon + 1);
  drawLabel(text, 167, 125, 1);

  drawTime(shown.tm_hour, shown.tm_min);
}

#endif
