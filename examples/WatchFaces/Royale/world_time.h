// World time: the digital time, date, map and city code follow the chosen city.
// The dial and the hour alarm always stay on home time.

static void useRule(const char *rule) {
  setenv("TZ", rule, 1);
  tzset();
}

// Hours east of UTC without summer time: the smaller of January and July.
static float standardOffset(const char *rule, int yearsSince1970) {
  useRule(rule);
  float smallest = 99;
  for (int month : {1, 7}) {
    tmElements_t noon = {0, 0, 12, 1, 1, (uint8_t)month, (uint8_t)yearsSince1970};
    time_t utc = makeTime(noon);
    struct tm local;
    localtime_r(&utc, &local);
    int days = local.tm_mday == 1 ? 0 : local.tm_mday == 2 ? 1 : -1;
    float offset = days * 24 + local.tm_hour - 12 + local.tm_min / 60.0f;
    if (offset < smallest) smallest = offset;
  }
  return smallest;
}

// Which part of the map lights up. UTC-1 and UTC have their own segment: the UK,
// Ireland, Iceland, Portugal with its islands, and West Africa.
static int mapSegment(float offset) {
  static const float last[] = {-9, -6, -2, 0, 3, 6, 9};
  int segment = 0;
  while (segment < 7 && offset > last[segment]) segment++;
  return segment;
}

const char *RoyaleWatch::shownRule() {
  return shownCity == HOME_CITY ? MY_TIMEZONE : worldCities[shownCity].rule;
}

// Moves one city east (+1) or west (-1). Home has its own place in the row.
void RoyaleWatch::stepCity(int direction) {
  const int places = WORLD_CITY_COUNT + 1;
  const float homeOffset = standardOffset(MY_TIMEZONE, currentTime.Year);
  int homePlace = 0;
  while (homePlace < WORLD_CITY_COUNT &&
         standardOffset(worldCities[homePlace].rule, currentTime.Year) <= homeOffset) {
    homePlace++;
  }
  int place = shownCity == HOME_CITY ? homePlace
              : shownCity < homePlace ? shownCity : shownCity + 1;
  place = (place + direction + places) % places;
  shownCity = place == homePlace ? HOME_CITY : place < homePlace ? place : place - 1;
  cityMinutesLeft = CITY_MINUTES + 1; // the current minute is already running
}

// The date and time to show, in the chosen city. Can be a day before or after.
struct tm RoyaleWatch::shownTime() {
  struct tm t = {};
  t.tm_year  = currentTime.Year + 70; // struct tm counts from 1900, this from 1970
  t.tm_mon   = currentTime.Month - 1;
  t.tm_mday  = currentTime.Day;
  t.tm_hour  = currentTime.Hour;
  t.tm_min   = currentTime.Minute;
  t.tm_wday  = currentTime.Wday - 1;
  t.tm_isdst = -1;
  if (shownCity == HOME_CITY) return t;

  useRule(MY_TIMEZONE);
  time_t utc = mktime(&t);
  useRule(shownRule());
  localtime_r(&utc, &t);
  return t;
}
