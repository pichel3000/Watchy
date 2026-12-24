// Watchy Royale: analogue dial, world map, day, date and a large digital time.
// No seconds, because the e-paper screen is only redrawn once a minute.
void WatchyBrain::drawRoyale(int variant) {
  const uint16_t back = variant == 0 ? GxEPD_WHITE : GxEPD_BLACK;
  const uint16_t ink  = variant == 0 ? GxEPD_BLACK : GxEPD_WHITE;
  const int hour = currentTime.Hour, minute = currentTime.Minute;
  char text[24];

  display.fillScreen(back);
  display.drawBitmap(0, 0, royale_background, 200, 200, back, ink);
  display.setTextColor(ink);

  // Centers text in a panel, given its middle and the baseline.
  auto centered = [&](const char *s, int middle, int baseline) {
    int16_t x1, y1;
    uint16_t w, h;
    display.getTextBounds(s, 0, 0, &x1, &y1, &w, &h);
    display.setCursor(middle - x1 - w / 2, baseline);
    display.print(s);
  };

  // Dial: a dark ring with a mark every five minutes, and two hands
  const int dialX = 51, dialY = 67;
  auto px = [&](float r, float a) { return dialX + (int)lroundf(r * sinf(a)); };
  auto py = [&](float r, float a) { return dialY - (int)lroundf(r * cosf(a)); };
  const float minuteAngle = 2 * PI / 60;

  display.fillCircle(dialX, dialY, 41, ink);
  display.fillCircle(dialX, dialY, 31, back);
  for (int i = 0; i < 60; i += 5) {
    float a = i * minuteAngle;
    if (i % 15 == 0) { // quarter hours: bold marks
      display.fillCircle(px(36, a), py(36, a), 3, back);
    } else {
      display.drawLine(px(34, a), py(34, a), px(38, a), py(38, a), back);
    }
  }
  auto hand = [&](float a, float length, float halfWidth) {
    float side = a + PI / 2;
    int x1 = px(halfWidth, side), y1 = py(halfWidth, side);
    int x2 = px(-halfWidth, side), y2 = py(-halfWidth, side);
    int dx = px(length, a) - dialX, dy = py(length, a) - dialY;
    display.fillTriangle(x1, y1, x2, y2, x1 + dx, y1 + dy, ink);
    display.fillTriangle(x2, y2, x1 + dx, y1 + dy, x2 + dx, y2 + dy, ink);
  };
  hand((hour % 12 * 60 + minute) * minuteAngle / 12, 18, 2.4);
  hand(minute * minuteAngle, 28, 1.0);
  display.fillCircle(dialX, dialY, 4, ink);
  display.fillCircle(dialX, dialY, 1, back);

  // Top panel: battery, and SYNC when the last time sync worked
  float charge = (getBatteryVoltage() - 3.3) / 0.9; // 3.3 V empty, 4.2 V full
  charge = charge < 0 ? 0 : charge > 1 ? 1 : charge;
  display.fillRect(108, 30, 26, 12, ink);
  display.fillRect(134, 33, 2, 6, ink);
  display.fillRect(110, 32, 22, 8, back);
  display.fillRect(111, 33, (int)(20 * charge), 6, ink);
  display.setFont(&DIN_1451_Engschrift_Regular12pt7b);
  if (lastResult == TIME_SYNC_OK) centered("SYNC", 163, 43);

  // Middle panel: the world
  display.drawBitmap(103, 55, royale_map, 82, 44, ink);

  // Small panels: weekday, and the date as day-month
  snprintf(text, sizeof(text), "%s", dayShortStr(currentTime.Wday));
  for (char *c = text; *c; c++) *c = toupper(*c);
  centered(text, 122, 125);
  snprintf(text, sizeof(text), "%d-%d", currentTime.Day, currentTime.Month);
  centered(text, 167, 125);

  // Bottom panel: the time
  display.setFont(&Technology40pt7b);
  snprintf(text, sizeof(text), "%d:%02d", hour, minute);
  centered(text, 98, 187);
}
