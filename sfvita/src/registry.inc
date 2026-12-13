// Subset of Android Provider.kt validated with audio and video samples.
enum Source { IT, EN, ES, FR, DE, LANG_COUNT, COUNT = 13 };
constexpr int PL = 5, PT_BR = 6; // UI locales only, not provider IDs
const string classes[COUNT] = {
    "StreamingCommunity", "StreamingCommunity", "PlutoTvEs", "FrenchStream", "FilmPalast", "IptvOrg",
    "IptvSpain",          "PlutoTvMx",          "PlutoTvAr", "PlutoTvDe",    "PlutoTvFr",  "PlutoTvIt",
    "PlutoTvUs"};
const string codes[COUNT] = {"it", "en", "es", "fr", "de", "en", "es", "es", "es", "de", "fr", "it", "en"};
const string names[COUNT] = {"StreamingCommunity", "StreamingCommunity (EN)",
                             "Pluto TV ES",        "FrenchStream",
                             "Filmpalast",         "IPTV-All World",
                             "IPTV Spain",         "Pluto TV MX",
                             "Pluto TV AR",        "Pluto TV DE",
                             "Pluto TV FR",        "Pluto TV IT",
                             "Pluto TV US"};
const string roots[COUNT] = {
    "https://streamingunity.fun/it",
    "https://streamingunity.fun/en",
    "https://raw.githubusercontent.com/BuddyChewChew/app-m3u-generator/main/playlists/plutotv_es.m3u",
    "https://fs16.lol",
    "https://filmpalast.to",
    "https://iptv-org.github.io/iptv/index.m3u",
    "https://iptv-org.github.io/iptv/languages/spa.m3u",
    "https://raw.githubusercontent.com/BuddyChewChew/app-m3u-generator/main/playlists/plutotv_mx.m3u",
    "https://raw.githubusercontent.com/BuddyChewChew/app-m3u-generator/main/playlists/plutotv_ar.m3u",
    "https://raw.githubusercontent.com/BuddyChewChew/app-m3u-generator/main/playlists/plutotv_de.m3u",
    "https://raw.githubusercontent.com/BuddyChewChew/app-m3u-generator/main/playlists/plutotv_fr.m3u",
    "https://raw.githubusercontent.com/BuddyChewChew/app-m3u-generator/main/playlists/plutotv_it.m3u",
    "https://raw.githubusercontent.com/BuddyChewChew/app-m3u-generator/main/playlists/plutotv_us.m3u"};
const unsigned char support[COUNT] = {3, 3, 2, 3, 3, 2, 2, 2, 2, 2, 2, 2, 2};
const string labels[COUNT] = {"Italiano", "English", "Español", "Français", "Deutsch",  "English", "Español",
                              "Español",  "Español", "Deutsch", "Français", "Italiano", "English"};
string localeLabel(int lang) {
    return lang == PL ? "Polski" : lang == PT_BR ? "Português (Brasil)" : labels[lang];
}
int languageOf(int id) {
    for (int i = 0; i < LANG_COUNT; i++)
        if (codes[id] == codes[i])
            return i;
    return EN;
}
bool liveSource(int id) {
    return id == ES || id >= LANG_COUNT;
}
string prefix(int src) {
    return src == IT ? "" : codes[src] + (!liveSource(src) ? "" : "-" + classes[src]) + "-";
}
