#include "media.hpp"
#include <cassert>
int main(int argc, char **argv) {
    curl_global_init(CURL_GLOBAL_DEFAULT);
    av_log_set_level(AV_LOG_QUIET);
    if (argc < 3)
        return 1;
    int src = atoi(argv[1]), tab = atoi(argv[2]), n = argc > 3 ? atoi(argv[3]) : 0;
    if (src < 0 || src >= COUNT)
        return 1;
    Feed f{src, tab};
    Client c(codes[src]);
    int status = 0;
    auto p = fetch(c, f, &cancelled, status);
    printf("src=%s tab=%d status=%d items=%zu\n", codes[src].c_str(), tab, status, p.list.size());
    if (n < 0 || p.list.size() <= size_t(n))
        return n < 0 && !p.list.empty() ? 0 : 1;
    auto t = p.list[n];
    Episode ep{};
    int season = 0;
    if (t.tv)
        t.slug = "only-murders-in-the-building";
}
if (t.tv) {
    {
        f.show = t;
        auto b = fetch(c, f, &cancelled, status);
        printf("episodes status=%d seasons=%zu count=%zu\n", status, b.seasons.size(), b.episodes.size());
        if (b.episodes.empty())
            return 2;
        ep = b.episodes[argc > 4 && src == DE ? b.episodes.size() - 1 : 0];
        season = b.season;
    }
}
printf("ID=%d S%d E%d\n", t.id, season, ep.n);
auto s = Resolver{c, &cancelled, 480, t, ep, season}.run();
if (s.url.empty()) {
    logmsg(s.error);
    return 3;
}
logmsg("HLS OK");
Media m;
if (!m.open(c, s)) {
    logmsg("media open failed");
    return 4;
}
int v = 0, a = 0;
while ((v < 24 || a < 24000) && v < 90 && av_read_frame(m.f, m.pkt) >= 0) {
    if (m.pkt->stream_index == m.vi)
        m.decode(m.video, m.pkt, [&](AVFrame *f) { v++; });
    if (m.pkt->stream_index == m.ai)
        m.decode(m.audio, m.pkt, [&](AVFrame *f) {
            int16_t pcm[16384];
            a += max(0, m.convert(f, (uint8_t *)pcm, 8192));
        });
    av_packet_unref(m.pkt);
}
printf("%dx%d frames=%d PCM=%d\n", m.video->width, m.video->height, v, a);
return (v >= 24 && a > 0) ? 0 : 5;
}
