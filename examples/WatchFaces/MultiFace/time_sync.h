// Sets the clock from the internet once a day. Same code as the AutoTime example.

const uint8_t  TIME_SYNC_HOUR       = 3;     // after summer/winter time changes
const uint32_t JOIN_TIMEOUT_MS = 15000; // give up after this, to save battery

// The library keeps this for its own "Sync NTP" menu item. We update it so that
// the menu item also uses the right offset, including summer time.
extern long gmtOffset;

enum SyncResult : uint8_t { TIME_SYNC_NEVER, TIME_SYNC_OK, TIME_SYNC_NO_WIFI, TIME_SYNC_NO_TIME };

// RTC_DATA_ATTR values survive the sleep between minutes, but not a reset.
RTC_DATA_ATTR uint8_t  lastResult   = TIME_SYNC_NEVER;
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

bool WatchyBrain::syncIsDue() {
  uint32_t t     = makeTime(currentTime);
  uint32_t today = t / 86400UL;

  bool wanted = lastSyncDay == 0 ||
                (today != lastSyncDay && currentTime.Hour >= TIME_SYNC_HOUR);
  if (!wanted) return false;
  if (failures == 0) return true;

  // After a failure: hourly for three tries, then every six hours.
  uint32_t wait = failures <= 3 ? 3600UL : 6 * 3600UL;
  if (t < lastTryTime) return true; // the clock was moved back by hand
  return t - lastTryTime >= wait;
}

void WatchyBrain::syncClock() {
  SyncResult result = TIME_SYNC_NO_WIFI;
  if (joinWifi()) {
    result = fetchTime() ? TIME_SYNC_OK : TIME_SYNC_NO_TIME;
  }
  wifiReason = disconnectReason; // read before we switch WiFi off ourselves
  WiFi.mode(WIFI_OFF);

  lastResult = result;
  if (result == TIME_SYNC_OK) {
    failures = 0;
  } else {
    if (failures < 255) failures++;
    lastTryTime = makeTime(currentTime);
  }
}

bool WatchyBrain::joinWifi() {
  disconnectReason = 0;
  WiFi.onEvent(onWifiDisconnect, ARDUINO_EVENT_WIFI_STA_DISCONNECTED);
  WiFi.mode(WIFI_STA);
  WiFi.begin(MY_WIFI_NAME, MY_WIFI_PASSWORD);

  uint32_t started = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - started > JOIN_TIMEOUT_MS) return false;
    delay(50);
  }
  return true;
}

bool WatchyBrain::fetchTime() {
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

// At most 17 characters fit on one line.
const char *WatchyBrain::statusText(char *line, size_t size) {
  switch (lastResult) {
  case TIME_SYNC_OK:
    snprintf(line, size, "Synced %02d/%02d", syncedDay, syncedMonth);
    return line;
  case TIME_SYNC_NO_TIME:
    return "No time server";
  case TIME_SYNC_NO_WIFI:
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
