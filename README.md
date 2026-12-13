# VitaFlix 0.6

Open **VitaFlix-0.6.vpk** in VitaShell to install or update STRFLX001. The app uses the Vita's Wi-Fi connection. No computer or companion app is needed for playback.

![Provider selection on PS Vita](tests/screens/providers-it.png)

## First launch

The menus follow the console language at startup. Italian, English, Spanish, French, German and Polish are supported. Other system languages use English. A change of language opens the provider picker on the next launch. Without a matching provider the initial selection uses English.

Use **L / R** to change the language filter and **X** to choose a provider. Tap a star or press **Square** to save a provider. **Triangle** in this screen switches between favorites and the full list. **Circle** from Home opens the picker again.

**START** opens playback settings. The default resolution is 480p and the startup buffer target is 10 seconds. For slow networks try 360p and 18 seconds. Tap the timeline or use left and right to seek in an on-demand video. Live broadcasts may have no seekable timeline.

## Providers

All entries come from [Streamflix Reborn](https://git.gay/streamflix-reborn2/streamflix) revision 114c10e0579dc9eecb6369e2a6061cc36c041a3a.

| Filter | Films and series | Live channels |
| --- | --- | --- |
| Italiano | StreamingCommunity | Pluto TV IT |
| English | StreamingCommunity (EN) | Pluto TV US, IPTV-All World |
| Deutsch | Filmpalast | Pluto TV DE |
| Español | — | Pluto TV ES, MX and AR, IPTV Spain |
| Français | FrenchStream | Pluto TV FR |

A language filter groups the sources as in the Android app. The audio language of an individual stream can vary. Each source passed a video and PCM decoding sample on the host. A source may still have offline channels, regional restrictions or incompatible media. VitaFlix plays compatible HTTPS HLS streams up to 1280 × 720. The app contains a small cache of listings and no video files. Use content you are authorised to access.

## Source and build

On Linux with VitaSDK, SDL2, zlib and pthread installed, set VITASDK and run the following in the extracted directory.

    bash build.sh

The rebuilt installer is written to sfvita/VitaFlix-0.6.vpk. The release entry point is sfvita/src/main.cpp. Registry and channel parsing are in registry.inc and channels.inc. Test drivers are separate. UI_TEST enables the scripted interface capture and is absent from the installer.

The dl directory includes FFmpeg 7.1.1 source and the dependency packages. To relink a modified FFmpeg build, edit the extracted FFmpeg tree and run the build again. ffbuild.sh configures the media libraries and the native client supplies the HTTPS protocol in src/https.c. See sfvita/assets/data/licenses for third-party notices. The optional artwork tools in vf/art are separate from the build.

## Checks

The tests folder includes the interface captures and short playback logs. Vita3K was used to test installation, startup and the interface. Network decoding tests used the desktop build of the provider and media code because the emulator could not resolve the remote host. No physical Vita test was available.
