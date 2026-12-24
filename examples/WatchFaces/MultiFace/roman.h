// The time in Roman numerals, between three columns.
static String toRoman(int n) {
  static const int VALUES[] = {50, 40, 10, 9, 5, 4, 1};
  static const char *const SIGNS[] = {"L", "XL", "X", "IX", "V", "IV", "I"};
  String s = "";
  for (int i = 0; i < 7; i++) {
    while (n >= VALUES[i]) {
      s += SIGNS[i];
      n -= VALUES[i];
    }
  }
  return s;
}

void WatchyBrain::drawRoman(int variant) {
  const uint16_t back = variant == 0 ? GxEPD_WHITE : GxEPD_BLACK;
  const uint16_t ink  = variant == 0 ? GxEPD_BLACK : GxEPD_WHITE;
  static const unsigned char *const DIGITS[] = {
      brutussmall_0, brutussmall_1, brutussmall_2, brutussmall_3, brutussmall_4,
      brutussmall_5, brutussmall_6, brutussmall_7, brutussmall_8, brutussmall_9};
  const int hour = currentTime.Hour, minute = currentTime.Minute;

  display.fillScreen(back);
  display.setTextColor(ink);
  display.setFont(&Words_Bold);

  // The Romans had no zero: midnight is XII, and a full hour stands alone.
  String hours = toRoman(hour == 0 ? 12 : hour);
  if (minute == 0) {
    drawCentered(hours, 100);
  } else {
    drawCentered(hours, 76);
    drawCentered(toRoman(minute), 124);
  }

  display.drawBitmap(0, 0, column_upright, 22, 76, back, ink);
  display.drawBitmap(178, 0, column_upright, 22, 76, back, ink);
  display.drawBitmap(62, 178, column_lying, 76, 22, back, ink);

  display.drawBitmap(86, 168, DIGITS[hour / 10], 6, 12, back, ink);
  display.drawBitmap(94, 168, DIGITS[hour % 10], 6, 12, back, ink);
  display.drawBitmap(105, 168, DIGITS[minute / 10], 6, 12, back, ink);
  display.drawBitmap(113, 168, DIGITS[minute % 10], 6, 12, back, ink);
}
