// Plain clock with the date, battery and result of the last time sync.
void WatchyBrain::drawStatus(int variant) {
  static const char *const DAYS[] = {"Sun", "Mon", "Tue", "Wed",
                                     "Thu", "Fri", "Sat"};
  static const char *const MONTHS[] = {"Jan", "Feb", "Mar", "Apr",
                                       "May", "Jun", "Jul", "Aug",
                                       "Sep", "Oct", "Nov", "Dec"};
  char line[32];

  display.fillScreen(variant == 0 ? GxEPD_WHITE : GxEPD_BLACK);
  display.setTextColor(variant == 0 ? GxEPD_BLACK : GxEPD_WHITE);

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
