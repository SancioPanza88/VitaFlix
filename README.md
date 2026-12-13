# VitaFlix 0.2.1

Stream films, series and live TV on PS Vita over Wi-Fi. Playback runs directly on the console.

<img src="tests/screens/en.png" width="48%" alt="English provider picker"> <img src="tests/screens/setting.png" width="48%" alt="English settings">

## Install

Open **VitaFlix-0.2.1.vpk** in VitaShell. It updates **STRFLX001** in place. The system version is **00.63** to allow upgrades from the previous packages. The app keeps your favourites and existing quality setting.

## English providers

Press **Circle** on Home and use **L/R** to select English.

| Provider | Catalogue |
| --- | --- |
| StreamingCommunity (EN) | On-demand films and series |
| NASA+ | On-demand documentaries, short videos and series from the NASA+ homepage |
| US Movies & Series | Eight live channels selected from the IPTV-org US playlist |
| Pluto TV US | Live TV |
| IPTV-All World | International live TV |

StreamingCommunity (EN) goes directly to the English site. If the primary address fails to connect, the app tries the other built-in address once. Both addresses serve the same catalogue. The other providers carry their own programmes.

To choose a preferred address, open **START → URL StreamingCommunity EN**. Tap a preset or enter a full HTTPS site address. **Triangle** cycles presets, **SELECT** clears, **START** saves and **Circle** cancels. A custom address outside the built-in pair stays separate. The Italian provider has its own setting.

If a stream fails, include the provider, operation and the number shown in parentheses in your report. Diagnostics are stored in ux0:data/streamflix/vita.log until the next launch. Availability varies by title, region and network. Use streams you are authorised to access.

## Controls

**Square** stars a provider. **Triangle** in the picker shows favourites. **START** on Home opens playback settings. Select 720p for H.264 up to 1280 × 720, or a lower resolution on slow Wi-Fi. Both Portuguese locales use Brazilian Portuguese. In the Brazilian channel lists, **SELECT + Left/Right** changes category. Local playlists use ux0:data/streamflix/iptv.m3u with an optional epg.xml alongside it.

## Build and verification

On Linux with VitaSDK, SDL2, zlib and pthread, set VITASDK and run

    bash build.sh

The installer is written to sfvita/VitaFlix-0.2.1.vpk. The entry point is sfvita/src/main.cpp. The dl directory includes FFmpeg 7.1.1 source and the dependency packages. See ffbuild.sh for configuration, sfvita/assets/data/licenses for third-party notices and the [test report](tests/README.md) for checks and limitations.

## Status and bug reports

VitaFlix is a work in progress built for personal use. Everything has been tested in Italy, mostly with the Italian interface and providers, so some things may not work in other languages, providers or countries.

If something doesn't work, [open a bug report](https://github.com/SancioPanza88/VitaFlix/issues/new/choose) and attach ux0:data/streamflix/vita.log. Copy the log with VitaShell before launching the app again, because it is replaced at every launch.

## Troubleshooting

**"DNS unavailable", "Provider unavailable" or nothing connects.** Some internet providers (common in the UK) block streaming sites at DNS level. Set a public DNS on the Vita:

1. Open **Settings → Network → Wi-Fi Settings** and select your network.
2. Choose **Advanced Settings** and set **DNS Settings** to **Manual**.
3. Enter **1.1.1.1** as primary DNS and **8.8.8.8** as secondary, then save and restart VitaFlix.

If it still fails, check whether other providers (for example Pluto TV) work, then open a bug report with the log.

**Playback stutters.** Use 480p in settings, or 360p with an 18 s startup buffer on slow Wi-Fi.

## Changelog

### 0.2.1 (14 December 2026)

Added
- NASA+: on-demand documentaries, short videos and series from the NASA+ homepage.
- US Movies & Series: eight live channels selected from the IPTV-org US playlist.
- URL StreamingCommunity EN setting, with presets or a custom HTTPS address.
- Brazilian Portuguese interface, Brazilian live TV providers, a local M3U playlist with optional EPG and channel categories (SELECT + Left/Right), adapted from VitaFlix-PTBR.
- Diagnostics log in ux0:data/streamflix/vita.log and error codes in messages.

Changed
- StreamingCommunity (EN) starts on the current site and falls back to a second address if the first one fails.
- System version 00.63, so the package installs over all previous builds and keeps favourites and settings.

Tested
- On a Linux desktop build: English home, search, a film and an episode on both StreamingCommunity addresses at 1280 × 720, including a simulated failure of the first address; NASA+ film, episode and search; all eight US channels; Italian film and episode regression; Pluto TV US.
- On Vita3K: boot with US English settings and 68 interface checks in five languages; a local 24-second H.264/AAC clip played with no dropped frames.
- Not yet tested on a physical console outside Italy or on a US network. See the [test report](tests/README.md).

### 0.1 (13 December 2026)

First public release (package VitaFlix-0.6.vpk).
- 13 providers in five language groups: films and series from StreamingCommunity, Filmpalast and FrenchStream, plus Pluto TV and IPTV live channels.
- Hardware H.264 playback of HTTPS HLS streams up to 1280 × 720.
- Interface in Italian, English, Spanish, French, German and Polish, with favourites, search and touch controls.
- Tested mainly with the Italian interface and providers.

Based on [VitaFlix](https://github.com/SancioPanza88/VitaFlix) and [Streamflix Reborn](https://git.gay/streamflix-reborn2/streamflix). Portuguese localisation and selected player changes adapted from [VitaFlix-PTBR](https://github.com/joaopedr00000/VitaFlix-PTBR) and [PR #1](https://github.com/SancioPanza88/VitaFlix/pull/1). Additional catalogues use [NASA+](https://plus.nasa.gov/) and [IPTV-org](https://github.com/iptv-org/iptv).
