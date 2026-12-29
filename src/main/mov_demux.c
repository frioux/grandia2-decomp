/* The movie's callbacks: errors, and passing video and audio on. */
#include "common.h"

/* a demultiplexed packet of the movie stream */
typedef struct {
    s32 type;
    u8 *header;
    u8 *data;
    u32 len;
    s64 pts;
    s64 dts;
} __attribute__((aligned(8))) MovPacket;

/* the read buffer */
typedef struct {
    u8 data[0x180000];
    s32 read;
    s32 write;
    s32 size;
} ReadBuf;

extern u8 movVideoDec[];
extern void videoDecBeginPut(u8 *, u32 *, u32 *, u32 *, u32 *);
extern void videoDecEndPut(u8 *, s32);
extern s32 videoDecPutTs(u8 *, s64, s64, s32, s32);
extern void *memcpy(void *, const void *, unsigned int);

s32 copy2area(u8 *d0, s32 n0, u8 *d1, s32 n1, u8 *s0, s32 m0, u8 *s1, s32 m1);

void movErrMessage(const char *message) {
}

s32 videoCallback(s32 mp, MovPacket *pkt, ReadBuf *buf) {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u8 *off;
    u32 n;
    u32 rest;
    u32 left;
    s32 r;

    off = pkt->data;
    rest = pkt->len;
    n = buf->data + buf->size - off;
    if (rest < n) {
        n = rest;
    }
    left = rest - n;
    videoDecBeginPut(movVideoDec, &a, &b, &c, &d);
    r = copy2area((a & 0x0FFFFFFF) | 0x20000000, b, (c & 0x0FFFFFFF) | 0x20000000, d, off, n, buf->data, left);
    if (r > 0) {
        if (videoDecPutTs(movVideoDec, pkt->pts, pkt->dts, a, r) == 0) {
            movErrMessage(STR_003FE900);
        }
    }
    videoDecEndPut(movVideoDec, r);
    return r > 0;
}

s32 pcmCallback(void) {
    return 0x1;
}

void proceedAudio(void) {
}

s32 copy2area(u8 *d0, s32 n0, u8 *d1, s32 n1, u8 *s0, s32 m0, u8 *s1, s32 m1) {
    if (n0 + n1 < m0 + m1) {
        return 0;
    } else {
        if (m0 >= n0) {
            memcpy(d0, s0, n0);
            memcpy(d1, s0 + n0, m0 - n0);
            memcpy(d1 + m0 - n0, s1, m1);
        } else if (m1 >= n0 - m0) {
            memcpy(d0, s0, m0);
            memcpy(d0 + m0, s1, n0 - m0);
            memcpy(d1, s1 + n0 - m0, m1 - (n0 - m0));
        } else {
            memcpy(d0, s0, m0);
            memcpy(d0 + m0, s1, m1);
        }
        return m0 + m1;
    }
    return 0;
}
