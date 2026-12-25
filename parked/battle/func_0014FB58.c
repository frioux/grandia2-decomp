#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 x;
    f32 y;
    f32 z;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
} Sprite;

typedef struct {
    Sprite *sprite;
    s32 unk4;
} Shape;

typedef struct {
    u8 unk0[0xC];
    Shape *shape;
} Work;

typedef struct {
    u8 unk0[0x38];
    f32 unk38;
    u8 unk3C[0x44];
    f32 x;
    f32 y;
    f32 z;
    u8 unk8C[0xC];
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    u32 colour[3];
    u8 unkB0[0x68];
    Work *work;
} Object;

extern void *D_001661A8;

void func_0014FB58(Object *object) {
    Shape *shape = object->work->shape;
    Sprite *sprite;
    s32 arg;

    (*(s32 (**)(void *))0x100A14)(D_001661A8);
    sprite = shape->sprite;
    arg = shape->unk4;
    sprite->x = object->x + object->offsetX;
    sprite->unk14 = object->colour[0];
    sprite->y = object->y + object->offsetY;
    sprite->unk18 = object->colour[1];
    sprite->z = object->z + object->offsetZ;
    sprite->unk1C = object->colour[2];
    (*(void (**)(Sprite *, s32, f32))0x100470)(sprite, shape->unk4, object->unk38);
}
