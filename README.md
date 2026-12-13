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

Based on [VitaFlix](https://github.com/SancioPanza88/VitaFlix) and [Streamflix Reborn](https://git.gay/streamflix-reborn2/streamflix). Portuguese localisation and selected player changes adapted from [VitaFlix-PTBR](https://github.com/joaopedr00000/VitaFlix-PTBR) and [PR #1](https://github.com/SancioPanza88/VitaFlix/pull/1). Additional catalogues use [NASA+](https://plus.nasa.gov/) and [IPTV-org](https://github.com/iptv-org/iptv).
