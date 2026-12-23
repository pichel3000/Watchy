// AutoTime - for Watchy v2.0
// A plain digital watchface that sets its own clock from the internet once a
// day. Before uploading, copy my_settings.example.h to my_settings.h and fill it in.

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

const uint8_t  SYNC_HOUR       = 3;     // after summer/winter time changes
const uint32_t WIFI_TIMEOUT_MS = 15000; // give up after this, to save battery

// The library keeps this for its own "Sync NTP" menu item. We update it so that
// the menu item also uses the right offset, including summer time.
extern long gmtOffset;

enum SyncResult : uint8_t { SYNC_NEVER, SYNC_OK, SYNC_NO_WIFI, SYNC_NO_TIME };

// RTC_DATA_ATTR values survive the sleep between minutes, but not a reset.
RTC_DATA_ATTR uint8_t  lastResult   = SYNC_NEVER;
RTC_DATA_ATTR uint8_t  wifiReason   = 0; // why WiFi failed, 0 = unknown
RTC_DATA_ATTR uint8_t  failures     = 0; // failed tries in a row
RTC_DATA_ATTR uint32_t lastSyncDay  = 0; // day number of last success, 0 = never
RTC_DATA_ATTR uint32_t lastTryTime  = 0; // watch time of last try, in seconds
RTC_DATA_ATTR uint8_t  syncedDay    = 0; // date of last success, for the screen
RTC_DATA_ATTR uint8_t  syncedMonth  = 0;

volatile uint8_t disconnectReason = 0;

void onWifiDisconnect(WiFiEvent_t event, WiFiEventInfo_t info) {
  disconnectReason = info.wifi_sta_disconnected.reason;
}

class AutoTimeWatchy : public Watchy {
public:
  explicit AutoTimeWatchy(const watchySettings &s) : Watchy(s) {}

  void drawWatchFace() override {
    if (syncIsDue()) {
      syncClock();
      RTC.read(currentTime); // show the corrected time straight away
    }
    drawFace();
  }

private:
  bool syncIsDue() {
    uint32_t t     = makeTime(currentTime);
    uint32_t today = t / 86400UL;

    bool wanted = lastSyncDay == 0 ||
                  (today != lastSyncDay && currentTime.Hour >= SYNC_HOUR);
    if (!wanted) return false;
    if (failures == 0) return true;

    // After a failure: hourly for three tries, then every six hours.
    uint32_t wait = failures <= 3 ? 3600UL : 6 * 3600UL;
    if (t < lastTryTime) return true; // the clock was moved back by hand
    return t - lastTryTime >= wait;
  }

  void syncClock() {
    SyncResult result = SYNC_NO_WIFI;
    if (joinWifi()) {
      result = fetchTime() ? SYNC_OK : SYNC_NO_TIME;
    }
    wifiReason = disconnectReason; // read before we switch WiFi off ourselves
    WiFi.mode(WIFI_OFF);

    lastResult = result;
    if (result == SYNC_OK) {
      failures = 0;
    } else {
      if (failures < 255) failures++;
      lastTryTime = makeTime(currentTime);
    }
  }

  bool joinWifi() {
    disconnectReason = 0;
    WiFi.onEvent(onWifiDisconnect, ARDUINO_EVENT_WIFI_STA_DISCONNECTED);
    WiFi.mode(WIFI_STA);
    WiFi.begin(MY_WIFI_NAME, MY_WIFI_PASSWORD);

    uint32_t started = millis();
    while (WiFi.status() != WL_CONNECTED) {
      if (millis() - started > WIFI_TIMEOUT_MS) return false;
      delay(50);
    }
    return true;
  }

  bool fetchTime() {
    WiFiUDP udp;
    NTPClient ntp(udp, settings.ntpServer.c_str(), 0); // 0 = plain UTC
    ntp.begin();
    bool ok = false;
    for (int i = 0; i < 4 && !ok; i++) {
      ok = ntp.forceUpdate(); // waits up to a second for a reply
    }
    time_t utc = ntp.getEpochTime();
    ntp.end();
    if (!ok || utc < 1767225600) return false; // before 2026: not believable

    // Convert to local time. The time zone rule handles summer time.
    setenv("TZ", MY_TIMEZONE, 1);
    tzset();
    struct tm local;
    localtime_r(&utc, &local);

    tmElements_t tm;
    tm.Year   = local.tm_year - 70; // struct tm counts from 1900, this from 1970
    tm.Month  = local.tm_mon + 1;
    tm.Day    = local.tm_mday;
    tm.Hour   = local.tm_hour;
    tm.Minute = local.tm_min;
    tm.Second = local.tm_sec;
    tm.Wday   = local.tm_wday + 1;
    RTC.set(tm);

    time_t localSeconds = makeTime(tm);
    gmtOffset   = (long)(localSeconds - utc);
    lastSyncDay = localSeconds / 86400UL;
    syncedDay   = tm.Day;
    syncedMonth = tm.Month;
    return true;
  }

  void drawFace() {
    static const char *const DAYS[] = {"Sun", "Mon", "Tue", "Wed",
                                       "Thu", "Fri", "Sat"};
    static const char *const MONTHS[] = {"Jan", "Feb", "Mar", "Apr",
                                         "May", "Jun", "Jul", "Aug",
                                         "Sep", "Oct", "Nov", "Dec"};
    char line[32];

    display.fillScreen(GxEPD_WHITE);
    display.setTextColor(GxEPD_BLACK);
    display.setTextWrap(false);

    display.setFont(&DSEG7_Classic_Bold_53);
    display.setCursor(5, 95);
    snprintf(line, sizeof(line), "%02d:%02d", currentTime.Hour,
             currentTime.Minute);
    display.print(line);

    display.setFont(&FreeMonoBold9pt7b);
    if (currentTime.Month >= 1 && currentTime.Month <= 12) {
      snprintf(line, sizeof(line), "%s %d %s",
               DAYS[(currentTime.Wday + 6) % 7], currentTime.Day,
               MONTHS[currentTime.Month - 1]);
      display.setCursor(5, 130);
      display.print(line);
    }

    snprintf(line, sizeof(line), "Batt %.2fV", getBatteryVoltage());
    display.setCursor(5, 155);
    display.print(line);

    display.setCursor(5, 185);
    display.print(statusText(line, sizeof(line)));
  }

  // At most 17 characters fit on one line.
  const char *statusText(char *line, size_t size) {
    switch (lastResult) {
    case SYNC_OK:
      snprintf(line, size, "Synced %02d/%02d", syncedDay, syncedMonth);
      return line;
    case SYNC_NO_TIME:
      return "No time server";
    case SYNC_NO_WIFI:
      switch (wifiReason) {
      case 201:
        return "WiFi not found";
      case 2:   // these all usually mean the password was refused
      case 15:
      case 202:
      case 204:
        return "Check password";
      default:
        snprintf(line, size, "WiFi error %d", wifiReason);
        return line;
      }
    default:
      return "Not synced";
    }
  }
};

watchySettings makeSettings() {
  watchySettings s;
  s.weatherUpdateInterval = 30; // weather isn't used by this face
  s.ntpServer             = MY_TIME_SERVER;
  s.gmtOffset             = 0; // replaced after the first sync
  s.vibrateOClock         = false;
  return s;
}

AutoTimeWatchy watchy(makeSettings());

void setup() { watchy.init(); }

void loop() {}
