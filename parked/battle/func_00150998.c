/* Parked: score 975. */
#include "common.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
//P
    u8 unk0[0x3C];
    s32 unk74;
    u8 unk40[0x34];
    u32 *unk3C;
//E
} Record;

typedef struct {
    u8 unk0[0x28];
    s32 unk34;
    u8 unk2C[4];
    u32 *motion;
    f32 unk40;
    s32 unk30;
    f32 unk38;
    u8 unk3C[4];
    f32 unk44;
    u8 unk48[4];
    s32 unk4C;
    s32 busy;
    s32 state;
    u8 unk58[0x34];
    f32 x;
    f32 unk90;
    f32 z;
    u8 unk98[0x88];
    Record *record;
    u8 unk124[0x38];
    s32 unk15C;
    u8 unk160[0xEC];
    f32 unk24C;
} Object;

extern f32 D_001656E8[];
extern s32 D_00165648;
extern void func_0012A0C8(Object *object, f32 *position, s32 a, f32 speed, f32 range);

void func_00150998(Object *object) {
    Record *record = object->record;
    u32 *motion;
    f32 length;
    f32 speed;
    f32 scale;

    if (object->busy != 0) {
        return;
    }
    switch (object->state) {
    case 0:
        motion = record->unk3C;
        object->unk30 = record->unk74;
        object->unk38 = 0.0f;
        object->motion = motion;
        object->unk34 = record->unk74;
        object->unk40 = 0.0f;
        length = motion[1];
        object->state++;
        object->unk4C = 0;
        object->unk44 = length - 1.0f;
        object->x = D_001656E8[8];
        object->unk90 = 0.0f;
        object->z = D_001656E8[10];
    case 1:
        break;
    default:
        return;
    }
    speed = object->unk15C * 9.6f;
    scale = 0.01f;
    if (D_00165648 == 12) {
        scale = object->unk24C;
    }
    func_0012A0C8(object, &object->x, 2, speed * scale, 10.0f);
}
