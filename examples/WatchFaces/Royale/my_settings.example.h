// TEMPLATE - don't put real details in this file, because it is on GitHub.
// Copy it to my_settings.h in this folder and fill in the copy. Git ignores
// my_settings.h, so your WiFi password stays on your computer.
#pragma once

// 1. Your WiFi. It must be a 2.4 GHz network: the watch can't see 5 GHz.
//    Capital letters matter in both.
#define MY_WIFI_NAME     "your-wifi-name"
#define MY_WIFI_PASSWORD "your-wifi-password"

// 2. Your time zone. Remove the // in front of ONE line.
//    Summer time is handled automatically.
//#define MY_TIMEZONE "GMT0BST,M3.5.0/1,M10.5.0"          // UK
//#define MY_TIMEZONE "IST-1GMT0,M10.5.0,M3.5.0/1"        // Ireland
//#define MY_TIMEZONE "CET-1CEST,M3.5.0,M10.5.0/3"        // Central Europe
//#define MY_TIMEZONE "EET-2EEST,M3.5.0/3,M10.5.0/4"      // Eastern Europe
//#define MY_TIMEZONE "EST5EDT,M3.2.0,M11.1.0"            // US/Canada Eastern
//#define MY_TIMEZONE "CST6CDT,M3.2.0,M11.1.0"            // US/Canada Central
//#define MY_TIMEZONE "MST7MDT,M3.2.0,M11.1.0"            // US/Canada Mountain
//#define MY_TIMEZONE "PST8PDT,M3.2.0,M11.1.0"            // US/Canada Pacific
//#define MY_TIMEZONE "AEST-10AEDT,M10.1.0,M4.1.0/3"      // Sydney/Melbourne

// 3. The short name for home, shown at the top of the watch. Up to 4 characters.
#define MY_HOME_CODE "HOME"

// 4. Time server. The default is fine.
#define MY_TIME_SERVER "pool.ntp.org"
