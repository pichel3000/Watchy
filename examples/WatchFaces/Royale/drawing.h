// Centers a label. "tighten" removes that many pixels between characters.
void RoyaleWatch::drawLabel(const char *text, int middle, int baseline, int tighten) {
  int16_t x1, y1;
  uint16_t w, h;
  display.setFont(&DIN_1451_Engschrift_Regular12pt7b);
  display.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  const int width = w - tighten * ((int)strlen(text) - 1);
  display.setCursor(middle - x1 - width / 2, baseline);
  for (const char *c = text; *c; c++) {
    char one[2] = {*c, 0};
    display.print(one);
    display.setCursor(display.getCursorX() - tighten, baseline);
  }
}

void RoyaleWatch::drawDial(int hour, int minute) {
  const int dialX = 51, dialY = 67;
  auto px = [&](float r, float a) { return dialX + (int)lroundf(r * sinf(a)); };
  auto py = [&](float r, float a) { return dialY - (int)lroundf(r * cosf(a)); };
  const float minuteAngle = 2 * PI / 60;

  // A dot for every hour, larger at 12, 3, 6 and 9
  for (int i = 0; i < 12; i++) {
    float a = i * 5 * minuteAngle;
    display.fillCircle(px(38, a), py(38, a), i % 3 == 0 ? 2 : 1, INK);
  }

  // WiFi at half past seven, struck through unless the last time sync worked
  display.drawBitmap(dialX - 16 - 8, dialY + 16 - 6,
                     lastSyncWorked() ? wifi_symbol : wifi_symbol_off, 17, 12, INK);
  // Alarm clock at half past four, struck through while the hour alarm is off
  display.drawBitmap(dialX + 16 - 6, dialY + 16 - 6,
                     hourAlarmOn ? alarm_symbol : alarm_symbol_off, 13, 13, INK);

  auto hand = [&](float a, float length, float halfWidth, uint16_t color) {
    float side = a + PI / 2;
    int x1 = px(halfWidth, side), y1 = py(halfWidth, side);
    int x2 = px(-halfWidth, side), y2 = py(-halfWidth, side);
    int dx = px(length, a) - dialX, dy = py(length, a) - dialY;
    display.fillTriangle(x1, y1, x2, y2, x1 + dx, y1 + dy, color);
    display.fillTriangle(x2, y2, x1 + dx, y1 + dy, x2 + dx, y2 + dy, color);
  };
  // The minute hand gets a thin outline, so the hands stay apart when they meet
  const float minuteHand = minute * minuteAngle;
  hand((hour % 12 * 60 + minute) * minuteAngle / 12, 18, 3.4, INK);
  hand(minuteHand, 32, 2.2, PAPER);
  hand(minuteHand, 31, 1.0, INK);
  display.fillCircle(dialX, dialY, 4, INK);
  display.fillCircle(dialX, dialY, 1, PAPER);
}

// Grey land, with the segment of the time on show in black
void RoyaleWatch::drawMap() {
  const int segment = mapSegment(standardOffset(shownRule(), currentTime.Year));
  display.drawBitmap(103, 55, royale_map, 82, 44, INK);
  display.drawBitmap(103, 55, map_segments[segment], 82, 44, INK);
}

// Battery, and the code of the city whose time is on show
void RoyaleWatch::drawStatusPanel() {
  float charge = (getBatteryVoltage() - 3.3) / 0.9; // 3.3 V empty, 4.2 V full
  charge = charge < 0 ? 0 : charge > 1 ? 1 : charge;
  display.fillRect(108, 30, 26, 12, INK);
  display.fillRect(134, 33, 2, 6, INK);
  display.fillRect(110, 32, 22, 8, PAPER);
  display.fillRect(111, 33, (int)(20 * charge), 6, INK);

  drawLabel(shownCity == HOME_CITY ? MY_HOME_CODE : worldCities[shownCity].code,
            163, 43);
}

// One digit out of seven segments. Unlit ones are shown as sparse dots, which
// look pale grey. A digit of -1 is blank.
void RoyaleWatch::drawDigit(int digit, int x, int baseline) {
  // Bit 0 is segment a, bit 6 is segment g
  static const uint8_t lit[10] = {0x3F, 0x06, 0x5B, 0x4F, 0x66,
                                  0x6D, 0x7D, 0x07, 0x7F, 0x6F};
  for (int i = 0; i < 7; i++) {
    const DigitSegment &s = digitSegments[i];
    if (digit >= 0 && (lit[digit] >> i & 1)) {
      display.drawBitmap(x + s.x, baseline + s.y, s.bitmap, s.w, s.h, INK);
      continue;
    }
    for (int row = 0; row < s.h; row++) {
      for (int col = 0; col < s.w; col++) {
        uint8_t bits = pgm_read_byte(&s.bitmap[row * ((s.w + 7) / 8) + col / 8]);
        if (!(bits >> (7 - col % 8) & 1)) continue;
        int sx = x + s.x + col, sy = baseline + s.y + row;
        bool dot = false;
        if (GHOST_SEGMENTS == 1) dot = sx % 4 == 0 && sy % 4 == 0;
        if (GHOST_SEGMENTS == 2) dot = sx % 2 == 0 && sy % 2 == 0 && sx % 4 == sy % 4;
        if (GHOST_SEGMENTS == 3) dot = sx % 2 == 0 && sy % 2 == 0;
        if (dot) display.drawPixel(sx, sy, INK);
      }
    }
  }
}

// Every digit has a fixed place, like on a real LCD
void RoyaleWatch::drawTime(int hour, int minute) {
  const int baseline = 187;
  drawDigit(hour >= 10 ? hour / 10 : -1, 21, baseline);
  drawDigit(hour % 10, 56, baseline);
  display.fillRect(94, 145, 6, 6, INK);
  display.fillRect(94, 168, 6, 6, INK);
  drawDigit(minute / 10, 103, baseline);
  drawDigit(minute % 10, 138, baseline);
}
