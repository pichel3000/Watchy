// Cities for world time, from west to east.
//
// Remove the // in front of a city to include it, or add // to leave it out.
// Your home time is always included: set it with MY_TIMEZONE in my_settings.h.
//
// To add a city, copy a line and keep the list in order. The last part is a
// "POSIX TZ" rule, which also handles summer time. Rules from tzdata 2026f.
#ifndef WORLD_CITIES_H
#define WORLD_CITIES_H

struct WorldCity {
  const char *code; // up to 4 characters, shown on the watch
  const char *name; // only for reading this list
  const char *rule;
};

const WorldCity worldCities[] = {
//{"PPG", "Pago Pago",            "SST11"},
  {"HNL", "Honolulu",             "HST10"},
//{"ANC", "Anchorage",            "AKST9AKDT,M3.2.0,M11.1.0"},
//{"YVR", "Vancouver",            "MST7"},
  {"LAX", "Los Angeles",          "PST8PDT,M3.2.0,M11.1.0"},
//{"YEA", "Edmonton",             "CST6"},
//{"DEN", "Denver",               "MST7MDT,M3.2.0,M11.1.0"},
//{"MEX", "Mexico City",          "CST6"},
  {"CHI", "Chicago",              "CST6CDT,M3.2.0,M11.1.0"},
  {"NYC", "New York",             "EST5EDT,M3.2.0,M11.1.0"},
//{"SCL", "Santiago",             "<-04>4<-03>,M9.1.6/24,M4.1.6/24"},
//{"YHZ", "Halifax",              "AST4ADT,M3.2.0,M11.1.0"},
//{"YYT", "St. John's",           "NST3:30NDT,M3.2.0,M11.1.0"},
  {"RIO", "Rio de Janeiro",       "<-03>3"},
//{"FEN", "Fernando de Noronha",  "<-02>2"},
//{"RAI", "Praia",                "<-01>1"},
//{"UTC", "UTC",                  "UTC0"},
//{"LIS", "Lisbon",               "WET0WEST,M3.5.0/1,M10.5.0"},
//{"LON", "London",               "GMT0BST,M3.5.0/1,M10.5.0"},
//{"MAD", "Madrid",               "CET-1CEST,M3.5.0,M10.5.0/3"},
  {"PAR", "Paris",                "CET-1CEST,M3.5.0,M10.5.0/3"},
//{"ROM", "Rome",                 "CET-1CEST,M3.5.0,M10.5.0/3"},
//{"BER", "Berlin",               "CET-1CEST,M3.5.0,M10.5.0/3"},
//{"STO", "Stockholm",            "CET-1CEST,M3.5.0,M10.5.0/3"},
//{"ATH", "Athens",               "EET-2EEST,M3.5.0/3,M10.5.0/4"},
//{"CAI", "Cairo",                "EET-2EEST,M4.5.5/0,M10.5.4/24"},
//{"JRS", "Jerusalem",            "IST-2IDT,M3.4.4/26,M10.5.0"},
//{"MOW", "Moscow",               "MSK-3"},
//{"JED", "Jeddah",               "<+03>-3"},
//{"THR", "Tehran",               "<+0330>-3:30"},
  {"DXB", "Dubai",                "<+04>-4"},
//{"KBL", "Kabul",                "<+0430>-4:30"},
//{"KHI", "Karachi",              "PKT-5"},
  {"DEL", "Delhi",                "IST-5:30"},
//{"KTM", "Kathmandu",            "<+0545>-5:45"},
//{"DAC", "Dhaka",                "<+06>-6"},
//{"RGN", "Yangon",               "<+0630>-6:30"},
//{"BKK", "Bangkok",              "<+07>-7"},
//{"SIN", "Singapore",            "<+08>-8"},
  {"HKG", "Hong Kong",            "HKT-8"},
//{"BJS", "Beijing",              "CST-8"},
//{"TPE", "Taipei",               "CST-8"},
//{"SEL", "Seoul",                "KST-9"},
  {"TYO", "Tokyo",                "JST-9"},
//{"ADL", "Adelaide",             "ACST-9:30ACDT,M10.1.0,M4.1.0/3"},
//{"GUM", "Guam",                 "ChST-10"},
  {"SYD", "Sydney",               "AEST-10AEDT,M10.1.0,M4.1.0/3"},
//{"NOU", "Noumea",               "<+11>-11"},
  {"WLG", "Wellington",           "NZST-12NZDT,M9.5.0,M4.1.0/3"},
};
const int WORLD_CITY_COUNT = sizeof(worldCities) / sizeof(worldCities[0]);

#endif
