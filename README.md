# CYGM — a dedicated CGM display

A ~$40 open-source glucose display you build yourself. CYGM puts shared readings
from **Dexcom Share**, **LibreLinkUp**, or **Nightscout** on a 2.8" color
touchscreen — with configurable bedside alerts, trend charts, weather, a night
face built for 3am, and over-the-air updates. No CYGM account, no CYGM
subscription.

CYGM is a **secondary display**. It reads what your CGM system publishes to its
cloud, so you keep using your official app or receiver and keep its alerts on.

**Website & device guide:** [cygm.me](https://cygm.me) ·
[cygm.me/guide/](https://cygm.me/guide/)

---

## Two devices

There are two CYGM devices, both open source. **This repository is the firmware for CYGM**, the 2.8" one,
and everything below describes it.

| | CYGM | [CYGM+](https://github.com/decibelkaos/CYGM-plus) |
|---|---|---|
| Status | Released | Beta, open to anyone who builds one |
| Screen | 2.8" 320×240 | 3.5" 480×320 |
| Board | JC2432W328C (ESP32) | JC3248W535C (ESP32-S3, 8 MB PSRAM) |
| Firmware | This repository, versions 1.x | [decibelkaos/CYGM-plus](https://github.com/decibelkaos/CYGM-plus), versions 2.x |
| Build and install | [cygm.me/build](https://cygm.me/build/) | [cygm.me/plus](https://cygm.me/plus/) |
| Extras | | A speaker that reads out the time and the weather, a ten-hour battery, a larger settings area |

CYGM+ is not a replacement. CYGM stays supported and keeps getting updates; the two share the idea, the
look and the alarm rules, and each has its own firmware because the boards are different. A CYGM+ image
does not run on a CYGM board, or the other way round.

### Already have a Vobot Mini Dock?

[**CYGM Vobot**](https://github.com/decibelkaos/CYGM-Vobot) is a fork of CYGM that runs as an app on the
[Vobot Mini Dock](https://dock.myvobot.com/), with no extra hardware to build. It reads the same three
services and follows the same range colors and alarm rules. See its
[project page](https://decibelkaos.github.io/CYGM-Vobot/) to install it.

## Hardware

| Part | Detail |
|---|---|
| Board | JC2432W328**C** — the **capacitive** variant (ESP32-D0WD, 2.4 GHz WiFi) |
| Display | 2.8" 320×240 ST7789 TFT (SPI @ 40 MHz) |
| Touch | CST820 capacitive (I2C) |
| Audio | Amplified speaker output (8002A); optional speaker makes alarms louder |
| Extras | RGB status LED, microSD slot, optional LiPo battery |
| Case | 3D-printable ([MakerWorld](https://makerworld.com/en/models/2542672-cygm-case)) |

A visually identical **resistive** board is sold under nearly the same name and
its touch will not work. Check the listing says capacitive.

The easiest install is the **browser flasher at [cygm.me](https://cygm.me)** —
no toolchain needed.

## Features

- **Three data sources**: Dexcom Share, LibreLinkUp, Nightscout — pick one
  on-device, switch anytime. Nightscout is a data source rather than a CGM
  maker, so through it CYGM shows any CGM your Nightscout setup already handles
- **Glanceable home screen**: big value with signed delta, a trend arrow drawn
  as a solid head with a fading trail so direction reads from across the room,
  a second arrow alongside it when glucose is moving fastest, and stale readings
  that visibly gray out
- **Polling, not magic**: CYGM checks the cloud about every 90 seconds. How
  often a genuinely new reading appears is set by your CGM system — Dexcom
  typically every five minutes, Libre 3 and 3 Plus as often as every minute
- **Charts**: 1/3/6/12/24 h with Low, Average, High and **Configured Range**,
  the share of readings between *your* configured warning thresholds. That is
  not clinical Time in Range. GMI and CV are shown as short-window estimates
  and are not comparable with a standard 14-day report
- **Alarm engine**: four threshold tiers, 28 tones (including a randomized loud
  sequence designed to reduce habituation), escalating volume, quiet hours,
  predictive low warning, a data-gap alert that suggests likely causes, and a
  non-disableable urgent-low safety floor with a full-screen takeover. On the
  High Alarm, High Warning and Low Warning tiers an unanswered alarm goes quiet
  after three minutes and sounds again two readings later if you are still out
  of range, and a per-tier **Keep Sounding** switch removes that pause. The low
  end never goes quiet at all, deliberately: the urgent-low floor and the Low
  Alarm both sound until somebody answers them, and that is permanent
- **Night face**: scheduled dim hands the screen to one huge zone-colored
  number; the time stays small in the top bar so it is not misread as a
  glucose value
- **Units & locale**: mg/dL and mmol/L, 12/24 h clock, 80+ timezones, weather
  with sunrise/sunset
- **OTA updates** over WiFi, with a one-time card after each update listing
  what changed; optional CSV logging to microSD
- **Runs fine without a battery**: settings survive power loss, so a
  permanently plugged-in build comes back up configured after an outage

## Privacy

There is no CYGM account and no CYGM cloud. CGM credentials are stored locally
on the device and are sent only to the CGM service you selected, when CYGM signs
in to it. Readings go from that service straight to your device; none pass
through a CYGM server. Flash and storage encryption are **not** enabled in this
build, and firmware images are not separately signed, so install only from a
source you trust and run **Erase Device** before passing a unit on.

A device does check in with cygm.me so it can be counted: a random id it made up
for itself, its firmware version and, if you set a weather place, that city and
its rounded coordinates. No glucose data and no sign-in details are in it.

Full detail, including every host the device contacts:
[cygm.me/privacy/](https://cygm.me/privacy/).

## Building from source

Requires [ESP-IDF v5.5](https://docs.espressif.com/projects/esp-idf/) and its
toolchain.

```bash
idf.py build
idf.py -p <PORT> flash monitor
```

Notes:
- After changing any `CONFIG_MBEDTLS_*` option: `idf.py fullclean && idf.py build`.
  The TLS buffer configuration in `sdkconfig.defaults` is load-bearing on this
  no-PSRAM board — see the comments there before changing it.
- LVGL is **v8.4** (via `esp_lvgl_port`); the UI deliberately avoids LVGL
  animations, shadows, and label recoloring, which destabilize this hardware.

## Repository layout

```
main/
├── hardware/    # display/touch, audio, battery, LED
├── features/    # time/SNTP, weather, geocoding, glucose history, OTA checker
├── ui/          # each screen, the chart, and the alarm/night UI
├── tasks/       # FreeRTOS background task orchestration
├── *_api.c      # Dexcom Share / LibreLinkUp / Nightscout clients
└── main.c       # entry point, alarm engine, trend arrow renderer
```

## Documentation

- [Device guide](https://cygm.me/guide/) — setup, every screen, tips,
  troubleshooting
- [Release notes](https://github.com/decibelkaos/CYGM/releases) — what changed
  in each version
- [Project wiki pages](docs/wiki/Home.md) — installation, connecting a CGM,
  daily use, building from source
- [CYGM+](https://github.com/decibelkaos/CYGM-plus) — the 3.5" device
- [CYGM Vobot](https://github.com/decibelkaos/CYGM-Vobot) — the CYGM fork for
  the Vobot Mini Dock

## Contributing

Bug reports, hardware testing and pull requests are welcome: see
[CONTRIBUTING.md](CONTRIBUTING.md). The people who have already helped are in
[CONTRIBUTORS.md](CONTRIBUTORS.md). Never post a password, a token or a
Nightscout address in an issue.

## Third-party services

- [Open-Meteo](https://open-meteo.com/) — weather and place-name geocoding (CC BY 4.0)
- [Zippopotam.us](https://zippopotam.us/) — postal-code lookup

## License

MIT — built for the diabetes DIY community. #WeAreNotWaiting

---

**⚠️ Medical disclaimer**: CYGM is an open-source **experimental secondary CGM
display**. It is **not FDA-cleared or FDA-approved** and has **not been
clinically validated**. Do not use it as the sole basis for a treatment
decision, or as a replacement for your prescribed CGM receiver or app and its
alerts. Always confirm glucose information on your official CGM system before
dosing or treating.
