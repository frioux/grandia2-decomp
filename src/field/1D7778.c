#include "common.h"

typedef struct {
    u8 pad0[7];
    u8 flags;
} Sub001D7778;

typedef struct {
    u8 pad0[0x14];
    f32 unk14, unk18, unk1C, unk20;
    s32 value;
    u8 pad28[0xC];
    s32 angle;
    u8 pad38[0xD];
    s8 state;
    u8 pad46[2];
    s16 timer;
    u8 pad4A[2];
    Sub001D7778 *sub;
    u8 pad50[0x64];
    s32 unkB4;
} Act001D7778;

s32 ChrTenantOpWait(void *arg0, Act001D7778 *o, s32 arg2, s32 frames) {
    o->angle = o->value * 360.0 / 65536.0;
    if (o->timer > 0) {
        o->timer--;
    } else if (o->state == 2) {
        o->state = 0;
        if (o->sub != 0) {
            o->sub->flags &= 0xF7;
        }
        return 0;
    } else {
        o->state = 2;
        o->timer = frames;
        if (arg2 == 1 && o->sub != 0) {
            o->sub->flags |= 8;
        }
        o->unk14 = 0;
        o->unk18 = 0;
        o->unk20 = 0;
        if (o->unkB4 == 0) {
            o->unk1C = 0;
        }
    }
    return 1;
}
