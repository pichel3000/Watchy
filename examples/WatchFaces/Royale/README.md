# Watchy Royale

A digital watch with an analogue dial for the **Watchy v2.0**, inspired by the Casio AE-1200WH.

![Three Royale screens: home time, world time in Tokyo, and the light background](screenshots.png)

*Home time, world time (Tokyo, already tomorrow) and the light background. These pictures are rendered from the watchface code.*

## What it does

- LCD-style digits, with the unused segments in pale grey
- World time: the time, date, city code and map follow the city you choose, while the dial stays on home time
- Sets its own clock over WiFi once a day, including summer time
- Hour alarm that only buzzes if the watch has moved in the last few minutes, so it stays quiet on the bedside table
- Dark or light background

The WiFi symbol is struck through if the last time sync failed. The alarm clock is struck through while the hour alarm is off. There are no seconds, because e-paper refreshes too slowly for them.

## Buttons

| Button | Press | Hold |
| --- | --- | --- |
| Top left | Hour alarm on or off | Dark or light background |
| Bottom left | Watchy menu | |
| Top right | Next city to the east | |
| Bottom right | Next city to the west | |

The watch goes back to home time by itself after a couple of minutes.

## Setting it up

1. Set up the Arduino IDE for Watchy with the [official guide](https://watchy.sqfmi.com/docs/getting-started), and choose board revision v2.0.
2. Download this `Royale` folder.
3. Copy `my_settings.example.h` to `my_settings.h`. Fill in your WiFi (2.4 GHz only), your time zone and a short name for home.
4. Optional: choose your cities in `world_cities.h`, by adding or removing the `//` in front of each line.
5. Open `Royale.ino` and upload it.

Uploading replaces the watchface that is on your watch now.

**Keep your WiFi password private:** Git ignores `my_settings.h`, but the password is also inside any `.bin` file you compile. Share the source, not the `.bin`.

There are more things to adjust at the top of `royale.h`, such as how visible the grey segments are.

## Compatibility

Made for and used on v2.0. It has not been tested on other versions. The v3 buttons work the other way round electrically, so the code would need changes.

## Credits

- Label font from Brainwork for Watchy by Frans van Bellen (MIT, see `LICENSE-Brainwork`)
- World map from [Natural Earth](https://www.naturalearthdata.com) (public domain)
- Built on the [Watchy library](https://github.com/sqfmi/Watchy) by SQFMI (MIT)
- Code written with Claude

This is a hobby project with no connection to Casio.
