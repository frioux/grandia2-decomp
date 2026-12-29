/* Parked: score 20. The disc stores unk18 before the -1 in handle. */
#include "common.h"
#include "slots.h"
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
extern void BattleFree(void *);

/* Frees what a slot holds before it is used again. */
#define RELEASE_EFFECT(e) \
    do { \
        if ((e)->type != 0) { \
            if ((e)->handle >= 0) { \
                func_00121848((e)->handle); \
            } \
            if ((e)->work != NULL) { \
                BattleFree((e)->work); \
            } \
        } \
    } while (0)

void func_0011F6F0(s32 type, s32 slot, Vec3 *pos, s32 arg3) {
    Unk16D2C8 *e = &D_0016D2C8[slot];
    RELEASE_EFFECT(e);
    e->type = type;
    e->handle = -1;
    e->unk18 = arg3;
    e->unk4 = 0;
    e->work = NULL;
    e->rand = (s32) ((syRand() * 0.000030517578125f) * 65535.0f);
    e->pos = *pos;
}
