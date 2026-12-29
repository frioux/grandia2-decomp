/* score 1480: the same instructions, but the constants and the saved copies are in other registers and the first stores in another order. */
#include "common.h"

typedef struct {
    u8 unk0[0x18];
    s32 flags;
} Sprite;
typedef struct {
    union {
        u64 data;
        u32 word[2];
    } u;
    u64 reg;
} GsPacked;
extern GsPacked thPacketBuffer[];
extern void th_alphablend(void *);
extern u64 gsGetZbufPage(void);
extern void vifDirectSend(void *, s32);

void thEntrySendGsState(s32 *mode, Sprite *sprite, s32 half) {
    GsPacked *p = thPacketBuffer;
    GsPacked *color = &p[2];
    s32 count;
    u64 blend;
    u64 zbp;
    u64 zbuf;
    s32 loops;

    loops = sprite->flags & 4 ? 6 : 4;
    p->u.data = loops | (1UL << 15) | (1UL << 60);
    p[0].reg = 0xE;
    p[1].reg = 0x47;
    p[1].u.data = 0x5000D;
    color->u.word[0] = half ? 0 : 0x80;
    color->u.word[1] = 0x80;
    color->reg = 0x3B;
    p[3].u.data = 1;
    p[3].reg = 0x1A;
    count = 4;
    if (sprite->flags & 4) {
        count = 6;
        th_alphablend(p + 4);
        p[5].u.data = 0;
        p[5].reg = 0x4A;
        blend = 1;
    } else {
        blend = 0;
    }
    if (*mode & 0x80) {
        blend = 0;
    }
    if (*mode & 0x100) {
        blend = 1;
    }
    p = &thPacketBuffer[count];
    p->reg = 0x4E;
    zbp = gsGetZbufPage();
    zbuf = (blend << 32) | 0x3A000000;
    p->u.data = zbp | zbuf;
    vifDirectSend(thPacketBuffer, ++count);
}
