/* score 65: same size as the disc, registers differ. */
#include "common.h"

typedef struct {
    u8 *base;
    s32 unk4;
    s32 count;
    s32 wpos;
    s32 rpos;
    s32 frac;
    s32 size;
    u8 pad[0x40 - 0x1C];
    s32 sema;
} R;
extern void WaitSema(s32);
extern void SignalSema(s32);

void viBufBeginPut(R *r, u8 **p0, s32 *n0, u8 **p1, s32 *n1) {
    s32 free;
    s32 pos;
    s32 n;
    s32 t;
    s32 room;
    s32 data;
    s32 size;

    WaitSema(r->sema);
    n = r->rpos;
    t = n + 2;
    free = ((r->count - t) << 11) - r->frac;
    pos = (((r->wpos + n) << 11) + r->frac) % r->size;
    room = r->size - pos;
    if (room >= free) {
        data = (s32)r->base;
        *n0 = free;
        *n1 = 0;
        *p0 = (u8 *)(data + pos);
        *p1 = 0;
    } else {
        *n0 = room;
        data = (s32)r->base;
        size = r->size;
        *p0 = (u8 *)(data + pos);
        *p1 = (u8 *)data;
        *n1 = free - (size - pos);
    }
    SignalSema(r->sema);
}

