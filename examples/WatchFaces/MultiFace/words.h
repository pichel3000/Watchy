// The time in words: hours in bold, minutes in light.
void WatchyBrain::drawWords(int variant) {
  static const char *const units[] = {"zero", "one", "two", "three", "four",
                                      "five", "six", "seven", "eight", "nine"};
  // 10 to 19, split so that long words fit. "eigh" + "teen" is deliberate.
  static const char *const teens[][2] = {
      {"ten", ""},     {"eleven", ""},  {"twelve", ""}, {"thir", "teen"},
      {"four", "teen"}, {"fif", "teen"}, {"six", "teen"}, {"seven", "teen"},
      {"eigh", "teen"}, {"nine", "teen"}};
  static const char *const tens[] = {"", "", "twenty", "thirty", "forty", "fifty"};
  const int lineStep = 47;

  display.fillScreen(variant == 0 ? GxEPD_WHITE : GxEPD_BLACK);
  display.setTextColor(variant == 0 ? GxEPD_BLACK : GxEPD_WHITE);

  int y = 42;
  auto line = [&](const char *text) {
    if (!*text) return;
    display.setCursor(8, y);
    display.print(text);
    y += lineStep;
  };
  auto number = [&](int n) {
    if (n < 10) {
      line(units[n]);
    } else if (n < 20) {
      line(teens[n - 10][0]);
      line(teens[n - 10][1]);
    } else {
      line(tens[n / 10]);
      if (n % 10) line(units[n % 10]);
    }
  };

  display.setFont(&Words_Bold);
  if (currentTime.Hour == 0) {
    line("mid"); // too wide for one line
    line("night");
  } else {
    number(currentTime.Hour);
  }

  display.setFont(&Words_Light);
  if (currentTime.Minute == 0) {
    if (currentTime.Hour != 0) line("o'clock");
  } else {
    if (currentTime.Minute < 10) line("oh");
    number(currentTime.Minute);
  }
}
