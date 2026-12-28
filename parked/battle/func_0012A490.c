/* Parked: score 2265. */
#include "common.h"

typedef struct  {
    u8 unk0[0x40];
    s32 height;
    s32 heightAlt;
    u8 unk48[8];
} Kind;
typedef struct  {
    u8 unk0[0x38];
    s32 height;
} MoveHeight;
typedef struct  {
    s32 id;
    u8 unk4[0x44];
    s32 command;
    u8 unk4C[0xC];
    s32 target;
    u8 unk5C[0x14];
    f32 radius;
    s32 move;
    u8 unk78[0xA8];
    s32 *kind;
    u8 unk124[0x38];
    s32 unk15C;
    u8 unk160[0xEC];
    f32 scale;
    u8 unk250[4];
} Actor;
extern Actor D_00161B18[];
extern u8 *D_00161B00;
extern s32 D_00165648;
extern void BtlUnitMoveToward(Actor *self, f32 *position, s32 mode, s32 i, f32 speed, f32 height);

void func_0012A490(Actor *self) {
    f32 scale = 0.01f;
    s32 target = self->target;
    f32 *position = (f32 *) (((u8 *) (&D_00161B18[target])) + 0x80);
    f32 radius;
    f32 height;
    s16 temp_new;
    if (D_00165648 == 0xC) {
        scale = self->scale;
    }
    radius = self->radius;
    radius += D_00161B18[target].radius;
    if (self->id < 4) {
        Kind *kind = ((Kind *) D_00161B00) + ((*self->kind) - 1);
        if (self->command == 0x86) {
            height = kind->heightAlt;
        } else {
            height = kind->height;
        }
    } else {
        height = *((s32 *) ((((u8 *) self->kind) + (self->move * 0x3C)) + 0xFC));
    }
    temp_new = self->unk15C;
    do {
        BtlUnitMoveToward(self, position, 3, target, (temp_new * 9.6f) * scale, radius + height);
    }
    while (0);
}
