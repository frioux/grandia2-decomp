#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    s32 flags;
    s32 timer;
    s32 value;
    Vec position;
    f32 unk18;
    f32 scale;
    u8 unk20[8];
    f32 unk28;
    f32 unk2C;
} Unk16F950;

extern Unk16F950 btlHudDamageNums[32];

void BtlHudDamageNumSpawn(s32 value, Vec *position, s32 flags) {
    Unk16F950 *p = btlHudDamageNums;
    s32 i;

    for (i = 0; i < 32; i++, p++) {
        if (p->flags == 0) {
            break;
        }
    }
    if (i < 32) {
        p->value = value;
        p->flags = flags;
        p->timer = 0;
        p->position = *position;
        if (flags & 0x1000) {
            p->unk18 = -96.0f;
            p->scale = 2.0f;
        } else {
            p->unk18 = 0;
            if (flags & 0x2000) {
                p->scale = 1.3f;
            } else {
                p->scale = 1.0f;
            }
        }
        p->unk28 = p->unk2C = 0.0f;
    }
}
