#include "common.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    f32 x;
    f32 y;
    f32 z;
} Shape;

typedef struct {
    u8 unk0[0xC];
    Shape *shape;
} Work;

typedef struct {
    u8 unk0[0xA8];
    s32 angle;
    u8 unkAC[0x6C];
    Work *work;
} Object;

void VictoryThrownDraw(Object *object) {
    Shape *shape = object->work->shape;

    njPushMatrixEx();
    (*(s32 (**)(s32, f32, f32, f32))njTranslateSlot)(0, shape->x, shape->y, shape->z);
    njRotateY(0, object->angle);
    njRotateX(0, 0x4000);
    njCnkEasyDrawObject((u8 *)shape + 0x10);
    (*(s32 (**)(void))njPopMatrixExSlot)();
}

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
} SpriteShape;

typedef struct {
    u8 unk0[0xC];
    SpriteShape *shape;
} SpriteWork;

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
    SpriteWork *work;
} SpriteObject;

extern void *btlVictoryPropTexList;

void VictoryPropDraw(SpriteObject *object) {
    SpriteShape *shape = object->work->shape;
    Sprite *sprite;
    s32 arg;
    ((s32 (*)(void *)) *(s32 *)njSetTextureSlot)(btlVictoryPropTexList);
    sprite = shape->sprite;
    arg = shape->unk4;
    sprite->x = object->x + object->offsetX;
    sprite->unk14 = object->colour[0];
    sprite->y = object->y + object->offsetY;
    sprite->unk18 = object->colour[1];
    sprite->z = object->z + object->offsetZ;
    sprite->unk1C = object->colour[2];
    ((void (*)(Sprite *, s32, f32)) *(s32 *)njCnkEasyDrawMotionSlot)(sprite, arg, object->unk38);
}
