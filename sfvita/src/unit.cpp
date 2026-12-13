#include "media.hpp"
#include <cassert>
int main() {
    uiLanguage = PT_BR;
    assert(tr("Film") == "Filmes" && tr("X   Pausa") == "X   Pausar");
    assert(tr("Home") == "Início" && localeLabel(PT_BR) == "Português (Brasil)");
    uiLanguage = 99;
    assert(tr("Film") == "Film");
    uiLanguage = 0;
    const string mixed = "#EXTM3U\n#EXT-X-STREAM-INF:RESOLUTION=640x360,CODECS=\"hvc1.1.6.L90.B0\"\nhevc.m3u8\n"
                         "#EXT-X-STREAM-INF:RESOLUTION=640x360,CODECS=\"avc1.64001e\"\navc.m3u8\n";
    experimentalHEVC = false;
    assert(variant("https://test.invalid/master.m3u8", mixed, 360).url == "https://test.invalid/avc.m3u8");
    experimentalHEVC = true;
    assert(variant("https://test.invalid/master.m3u8", mixed, 360).url == "https://test.invalid/hevc.m3u8");
    experimentalHEVC = false;
    set<string> storage;
    for (int id = 0; id < COUNT; id++) {
        assert(storage.insert(prefix(id)).second);
        assert(languageOf(id) < LANG_COUNT);
    }
    string unused;
    string example =
        "#EXTM3U\n#EXTINF:-1 tvg-id=\"one\" group-title=\"Group\",One\nhttps://example.invalid/video.m3u8\n";
    auto live = playlistItems(ES, example, "one", 1, "", unused);
    assert(live.list.size() == 1 && live.list[0].name == "One");
    assert(encodeTitles(live.list).find("video.m3u8") == string::npos);
    playlistItems(ES, example, "", 1, live.list[0].slug, unused);
    assert(unused == "https://example.invalid/video.m3u8");
    for (int src = EN; src <= DE; src++) {
        if (liveSource(src))
            continue;
        auto data = load("assets/data/" + prefix(src) + "home.json");
        auto cache = decodeTitles(data, src);
        assert(!cache.list.empty());
        auto items = decodeTitles(encodeTitles(cache.list), src);
        assert(cache.list.size() == items.list.size());
    }
    assert(audioMatch("ita", "it") && audioMatch("eng", "en") && audioMatch("fr-FR", "fr") &&
           audioMatch("ger", "de") && !audioMatch("it", "en"));
    auto x = variant("https://test.invalid/m.m3u8",
                     "#EXTM3U\n#EXT-X-STREAM-INF:RESOLUTION=1920x1080\na.m3u8\n#EXT-X-STREAM-INF:RESOLUTION="
                     "854x480\nb.m3u8\n",
                     720, "es");
    assert(x.url == "https://test.invalid/b.m3u8");
    string payload = "header";
    for (int i = 0; i < 9; i++) {
        payload += string("\x47\x40\x01\x10", 4);
        payload += string(184, '\0');
    }
    assert(Download::transportPayload(payload) && payload.size() == 9 * 188);
    payload.assign(2000, 'x');
    assert(!Download::transportPayload(payload));
    puts("OK provider IDs, live search and lookup, favourites, VOD caches, audio selection, resolution and "
         "TS data");
}
