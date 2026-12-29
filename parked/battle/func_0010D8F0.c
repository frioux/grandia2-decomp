/* Parked: score 20 (decomp-permuter's best; its temporaries are not the source's). */
#include "common.h"
#include "slots.h"

#pragma nosched
typedef struct  {
    u8 pad0[8];
    f32 x;
    f32 y;
    f32 z;
    u8 pad14[4];
    s32 flags;
    u8 pad1C[4];
    f32 unk20;
    f32 rx;
    f32 ry;
} Object0010D8F0;
typedef struct  {
    u8 pad0[0x20];
    Object0010D8F0 *object;
    u8 pad24[4];
    s32 motion;
    u8 pad2C[0xC];
    f32 frame;
    u8 pad3C[0x44];
    f32 x;
    f32 y;
    f32 z;
    u8 pad8C[0x1C];
    u16 flags;
    u8 padAA[0xA];
    f32 unkB4;
    f32 rx;
    f32 ry;
} Unit0010D8F0;
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Walk0010D9C0;
extern void ModelCalcNodePoints(Walk0010D9C0 *, Object0010D8F0 *);

void BtlUnitCalcModelPoints(Unit0010D8F0 *unit, s32 arg1, s32 arg2) {
    void (**new_var)(void);
    Walk0010D9C0 walk;
    Object0010D8F0 *object;
    unit->object->x = unit->x;
    unit->object->y = unit->y;
    do {
        unit->object->z = unit->z;
    }
    while (0);
    do {
        unit->object->unk20 = unit->unkB4;
        unit->object->flags = unit->flags;
    }
    while (0);
    unit->object->rx = unit->rx;
    unit->object->ry = unit->ry;
    (*((void (**)(void)) njPushMatrixExSlot))();
    njUnitMatrix(0);
    (*((void (**)(f32, s32)) njSetCnkMotionSlot))(unit->frame, unit->motion);
    object = unit->object;
    arg2++;
    arg2--;
    walk.unk0 = arg1;
    walk.unk8 = arg2;
    new_var = (void (**)(void)) njPopMatrixExSlot;
    walk.unkC = 0;
    walk.unk4 = 0;
    ModelCalcNodePoints(&walk, object);
    (*new_var)();
    asm("");
}
