// Small LCD-style letters and digits for the weekday and the date. Each one is
// made of segments, 16 pixels high and "width" wide (7 or 10 look right).
//
//    aaaa      Letters also use i and l (upper and lower middle), h and j
//   f    b     (upper diagonals, left and right) and k and m (lower
//    gggg      diagonals, left and right).
//   e    c
//    dddd
void RoyaleWatch::drawSmallSegment(char segment, int x, int y, int width) {
  const int right = width - 1, middle = width / 2 - 1;
  auto dot = [&](int dx, int dy) { display.drawPixel(x + dx, y + dy, INK); };

  switch (segment) {
  case 'a':
  case 'd': // two rows, the outer one longer
    for (int i = 1; i < right; i++) dot(i, segment == 'a' ? 0 : 15);
    for (int i = 2; i < right - 1; i++) dot(i, segment == 'a' ? 1 : 14);
    break;
  case 'g':
    for (int i = 2; i < right - 1; i++) { dot(i, 7); dot(i, 8); }
    break;
  case 'f':
  case 'b': // two columns, the outer one longer
    for (int i = 1; i < 7; i++) dot(segment == 'f' ? 0 : right, i);
    for (int i = 2; i < 7; i++) dot(segment == 'f' ? 1 : right - 1, i);
    break;
  case 'e':
  case 'c':
    for (int i = 9; i < 15; i++) dot(segment == 'e' ? 0 : right, i);
    for (int i = 9; i < 14; i++) dot(segment == 'e' ? 1 : right - 1, i);
    break;
  case 'i':
    for (int i = 2; i < 8; i++) { dot(middle, i); dot(middle + 1, i); }
    break;
  case 'l':
    for (int i = 8; i < 14; i++) { dot(middle, i); dot(middle + 1, i); }
    break;
  default: // diagonals
    for (int i = 0; i < 5; i++) {
      for (int thick = 0; thick < 2; thick++) {
        const int upper = 2 + i / 2 + thick, lower = middle + i / 2 + thick;
        if (segment == 'h') dot(upper, 2 + i);
        if (segment == 'j') dot(right - upper, 2 + i);
        if (segment == 'm') dot(lower, 9 + i);
        if (segment == 'k') dot(right - lower, 9 + i);
      }
    }
  }
}

void RoyaleWatch::drawSmallCharacter(char c, int x, int y, int width) {
  static const struct { char c; const char *segments; } shapes[] = {
      {'0', "abcdef"}, {'1', "bc"},     {'2', "abged"},   {'3', "abgcd"},
      {'4', "fgbc"},   {'5', "afgcd"},  {'6', "afgedc"},  {'7', "abc"},
      {'8', "abcdefg"}, {'9', "abcdfg"},
      // Only the letters that weekdays need
      {'A', "abcefg"}, {'D', "abcdil"}, {'E', "adefg"},   {'F', "aefg"},
      {'H', "febcg"},  {'I', "adil"},   {'M', "febchj"},  {'N', "febchm"},
      {'O', "abcdef"}, {'R', "abefgm"}, {'S', "afgcd"},   {'T', "ail"},
      {'U', "bcdef"},  {'W', "febckm"}};
  for (const auto &shape : shapes) {
    if (shape.c != c) continue;
    for (const char *s = shape.segments; *s; s++) drawSmallSegment(*s, x, y, width);
  }
}

// weekday: 0 is Sunday. Every character has a fixed place, like on a real LCD.
void RoyaleWatch::drawDate(int weekday, int day, int month) {
  static const char *const names[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
  const int y = 110;
  for (int i = 0; i < 3; i++) drawSmallCharacter(names[weekday][i], 105 + i * 13, y, 10);

  if (day >= 10) drawSmallCharacter('0' + day / 10, 148, y, 7);
  drawSmallCharacter('0' + day % 10, 156, y, 7);
  display.fillRect(164, y + 7, 4, 2, INK);
  if (month >= 10) drawSmallCharacter('0' + month / 10, 169, y, 7);
  drawSmallCharacter('0' + month % 10, 177, y, 7);
}
