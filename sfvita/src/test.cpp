#include "media.hpp"
int main(int argc, char **argv) {
    curl_global_init(CURL_GLOBAL_DEFAULT);
    Client c;
    bool tv = argc > 1;
    auto stream = resolve(c, tv ? 1955 : 66660, tv ? 320772 : 0, &cancelled);
    if (stream.url.empty()) {
        logmsg(stream.error);
        return 1;
    }
    Media m;
    if (!m.open(c, stream))
        return 2;
    int v = 0, a = 0, peak = 0;
    long long power = 0;
    while ((v < 510 || a < 900000) && v < 650 && av_read_frame(m.f, m.pkt) >= 0) {
        if (m.pkt->stream_index == m.vi)
            m.decode(m.video, m.pkt, [&](AVFrame *f) { v++; });
        if (m.pkt->stream_index == m.ai)
            m.decode(m.audio, m.pkt, [&](AVFrame *f) {
                int16_t pcm[16384];
                int n = m.convert(f, (uint8_t *)pcm, 8192);
                if (n < 0)
                    return;
                a += n;
                for (int i = 0; i < n * 2; i++) {
                    int x = pcm[i];
                    peak = max(peak, abs(x));
                    power += x * x;
                }
            });
        av_packet_unref(m.pkt);
    }
    auto fps = av_guess_frame_rate(m.f, m.f->streams[m.vi], nullptr);
    printf("Video %dx%d %.3f fps frames=%d, PCM=%d peak=%d RMS=%.1f, prefetched=%d\n", m.video->width,
           m.video->height, av_q2d(fps), v, a, peak, sqrt(power / (2. * max(1, a))), m.cache.hits);
    return v >= 510 && a > 0 && peak > 0 ? 0 : 3;
}
