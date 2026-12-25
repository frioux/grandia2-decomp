/* score 805, 30 rows differ: same size, different instructions. */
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

void func_00278DA8(R *r, u8 **p0, s32 *n0, u8 **p1, s32 *n1) {
    s32 free;
    s32 pos;

    WaitSema(r->sema);
    pos = (((r->wpos + r->rpos) << 11) + r->frac) % r->size;
    free = ((r->count - (r->rpos + 2)) << 11) - r->frac;
    if (r->size - pos >= free) {
        *n0 = free;
        *n1 = 0;
        *p0 = r->base + pos;
        *p1 = 0;
    } else {
        *n0 = r->size - pos;
        *p0 = r->base + pos;
        *p1 = r->base;
        *n1 = free - (r->size - pos);
    }
    SignalSema(r->sema);
}

