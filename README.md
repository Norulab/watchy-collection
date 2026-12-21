<a href="https://norulab.com/en/watch-faces/#atelier-15"><img src="https://norulab.com/assets/portfolio/norulab-studio.png" width="56" height="56" alt="Norulab"></a>

# Norulab • Watchy Collection

Fifteen faces in one firmware for the SQFMI Watchy v2.0 and V3. Press **Down** on the clock to move forward or **Up** to go back. The sequence wraps and the selection survives deep sleep. A reset returns to Quai 08. The Watchy menu keeps its normal controls.

![All 15 host-rendered previews, 10:08](preview.png)

[Choose your Watchy board](https://norulab.com/en/watch-faces/#atelier-watchy) · [Français](https://norulab.com/fr/cadrans/#atelier-watchy) · [Español](https://norulab.com/es/esferas/#atelier-watchy) · [Català](https://norulab.com/ca/esferes/#atelier-watchy)

The 200 × 200 monochrome renderer uses a custom pixel alphabet. It refreshes on minute changes and screen switches. These are e-paper interpretations without continuous animation.

| Face | Reading |
| --- | --- |
| Quai 08 | Split station board and day of month |
| Semaine | Weekly progress from Monday to Sunday |
| En marge | Hours over minutes with date in margin |
| Balise | Radar and approximate battery level based on voltage |
| Plein jour | Day and night ring, one turn per day |
| Magnétique | Two rows of moving dots |
| Siq | The sun sets behind a canyon each hour |
| Palmette | Two hands on a fan dial |
| Motel 59 | Offset digits and stars |
| Échappée | Slanted race numbers |
| Éclisse | Crossed bridge and small balance wheel |
| Impulsion | A wave crest moves with the minute |
| Banquise | Hours above the ice, minutes below |
| Bauhaus | Central hours and minutes in a moving window |
| Ligne de fuite | Sunset drive |

## Build and installation

Hardware preview. Check your board before installing. Uploading firmware replaces what is on your watch and can erase settings. Back up your existing firmware first. These are not Chronos ZIP files.

Install PlatformIO Core 6.2.0 in a Python 3.11 environment. From this repository, run `pio run -e watchy-v20` for the ESP32 v2.0 or `pio run -e watchy-v3` for the ESP32-S3 V3 with 8 MB flash. To install, add `-t upload --upload-port PORT` with the correct USB port. A bare firmware.bin contains only the application. Do not write it at offset zero. For the separate offline V3 edition, see [its guide](offline/README.md).

The host renderer and selector tests check 1,440 minute values for each of the 15 faces. Run `c++ -O2 -std=c++14 qa/render.cpp -o render && ./render > frames`. The output contains 15 grayscale frames of 40,000 bytes each. The preview uses a simulated display, so exact line rasterisation can vary. Physical testing is pending.

[Build status](https://github.com/Norulab/watchy-collection/actions) · [Watchy setup](https://watchy.sqfmi.com/docs/getting-started/) · [Atelier and Papier in the SQFMI gallery](https://watchy.sqfmi.com/watchfaces/) · [Norulab](https://norulab.com/en/watch-faces/)

Copyright 2026 Norulab. The watchface and build scripts are released under [GPL version 3](COPYING). The offline V3 driver incorporates SQFMI Watchy with its own licence and DSEG notices in offline/lib/WatchyOffline. Third-party framework and library licences remain applicable.

## More from Norulab

[Explore the Atelier collection](https://norulab.com/en/watch-faces/#atelier-15) or [ask about a custom design for an e-paper display](https://norulab.com/en/watch-faces/#watch-face-licensing).

**Free Garmin editions** · [Siq](https://norulab.com/garmin-watch-faces/siq/) · [Palmette](https://norulab.com/garmin-watch-faces/palmette/) · [Bauhaus](https://norulab.com/garmin-watch-faces/bauhaus/)

[Compare ten paid Garmin designs and see prices for France and Spain](https://norulab.com/en/watch-faces/#atelier-garmin) · [Check compatibility by watch model](https://norulab.com/en/watch-faces/garmin-collection/#finder)

**Wear OS 4+** · [Papier, a separate paid watch face](https://norulab.com/en/watch-faces/papier-wear-os/)
