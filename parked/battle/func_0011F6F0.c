/* Parked: score 20 (levers). */
#include "common.h"
#pragma nosched

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    s32 type;
    s32 unk4;
    u8 pad8[4];
    s32 handle;
    void *work;
    u8 pad14[4];
    s32 unk18;
    s32 rand;
    Vec3 pos;
} Unk16D2C8;

extern Unk16D2C8 D_0016D2C8[];
extern void func_00121848(s32);
extern void func_0010F570(void *);

void func_0011F6F0(s32 type, s32 slot, Vec3 *pos, s32 arg3) {
    Unk16D2C8 *e = &D_0016D2C8[slot];
    do {
        if (e->type != 0) {
            if (e->handle >= 0) {
                func_00121848(e->handle);
            }
            if (e->work != ((void *) 0)) {
                func_0010F570(e->work);
            }
        }
    }
    while (0);
    e->type = type;
    e->handle = -1;
    e->unk18 = arg3;
    e->unk4 = 0;
    e->work = (void *) 0;
    e->rand = (s32) (((*((s32 (**)(void)) 0x101970))() * 0.000030517578125f) * 65535.0f);
    e->pos = *pos;
}
