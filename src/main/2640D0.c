#include "common.h"

typedef struct {
    u8 unk0[0x18];
    s32 flags;
} Sprite;
typedef union {
    u64 data[2];
    u32 word[4];
} GsPacked;
extern GsPacked thPacketBuffer[];
extern void th_alphablend(void *);
extern u64 gsGetZbufPage(void);
extern void vifDirectSend(void *, s32);

void thEntrySendGsState(s32 *mode, Sprite *sprite, s32 half) {
    GsPacked *p = thPacketBuffer;
    GsPacked *color = &p[2];
    GsPacked *packet;
    s32 count;
    u64 blend;
    u64 zbp;
    u64 zbuf;
    s32 loops;

    loops = sprite->flags & 4 ? 6 : 4;
    p->data[0] = loops | (1UL << 15) | (1UL << 60);
    p[0].data[1] = 0xE;
    p[1].data[1] = 0x47;
    p[1].data[0] = 0x5000D;
    color->data[1] = 0x3B;
    color->word[1] = 0x80;
    color->word[0] = half ? 0 : 0x80;
    p[3].data[1] = 0x1A;
    p[3].data[0] = 1;
    count = 4;
    if (sprite->flags & 4) {
        count = 6;
        th_alphablend(p + 4);
        p[5].data[0] = 0;
        p[5].data[1] = 0x4A;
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
    packet = &thPacketBuffer[count];
    packet->data[1] = 0x4E;
    zbp = gsGetZbufPage();
    zbuf = (blend << 32) | 0x3A000000;
    packet->data[0] = zbp | zbuf;
    vifDirectSend(thPacketBuffer, ++count);
}
