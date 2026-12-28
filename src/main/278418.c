#include "common.h"

s32 videoDecGetState(u8 *p) {
    return *(s32 *)(p + 0xA8);
}

s32 videoDecSetState(u8 *p, s32 value) {
    s32 old = *(s32 *)(p + 0xA8);

    *(s32 *)(p + 0xA8) = value;
    return old;
}

typedef struct {
    s64 a, b;
    s32 c, d;
} M;
extern u8 movVideoDecViBuf[];
extern void viBufPutTs(u8 *, M *);

void videoDecPutTs(u8 *s, s64 a, s64 b, s32 c, s32 d) {
    M m;

    m.a = a;
    m.b = b;
    m.c = c - *(s32 *)(s + 0x48);
    m.d = d;
    viBufPutTs(movVideoDecViBuf, &m);
}
