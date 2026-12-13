#include <errno.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>
#include "libavformat/url.h"
#include "libavutil/error.h"
typedef struct {
    const unsigned char *ptr;
    int size, pos;
    void *owner;
} Input;
extern void *sc_read_url(const char *url, const unsigned char **bytes, int *size);
extern void sc_release(void *);
static int start(URLContext *h, const char *url, int flags) {
    Input *p = h->priv_data;
    if (flags & AVIO_FLAG_WRITE || strncmp(url, "https://", 8))
        return AVERROR(EINVAL);
    p->owner = sc_read_url(url, &p->ptr, &p->size);
    return p->owner ? 0 : AVERROR(EIO);
}
static int read_bytes(URLContext *h, unsigned char *out, int n) {
    Input *p = h->priv_data;
    if (n > p->size - p->pos)
        n = p->size - p->pos;
    if (n <= 0)
        return AVERROR_EOF;
    memcpy(out, p->ptr + p->pos, n);
    p->pos += n;
    return n;
}
static int64_t seek_to(URLContext *h, int64_t pos, int whence) {
    Input *p = h->priv_data;
    if (whence == AVSEEK_SIZE)
        return p->size;
    if (whence == SEEK_CUR)
        pos += p->pos;
    else if (whence == SEEK_END)
        pos += p->size;
    else if (whence != SEEK_SET)
        return AVERROR(EINVAL);
    if (pos < 0 || pos > p->size)
        return AVERROR(EINVAL);
    return p->pos = pos;
}
static int finish(URLContext *h) {
    Input *p = h->priv_data;
    sc_release(p->owner);
    return 0;
}
const URLProtocol ff_https_protocol = {.name = "https",
                                       .url_open = start,
                                       .url_read = read_bytes,
                                       .url_seek = seek_to,
                                       .url_close = finish,
                                       .priv_data_size = sizeof(Input)};
