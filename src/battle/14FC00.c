#include "common.h"
#include "btl_actor.h"
#include "slots.h"

typedef struct {
    s32 unk0;
    f32 x;
    f32 y;
    f32 z;
    u8 unk10[4];
    u8 model[0x34];
    s32 unk48;
} Shape;

typedef struct {
    u8 unk0[0xC];
    Shape *shape;
} Work;

void VictoryTossedDraw(Actor *object) {
    Shape *shape = ((Work *)object->work)->shape;

    njPushMatrixEx();
    (*(s32 (**)(s32, f32, f32, f32))njTranslateSlot)(0, shape->x, shape->y, shape->z);
    njRotateY(0, object->angle);
    njRotateX(0, shape->unk48);
    njCnkEasyDrawObject(shape->model);
    (*(s32 (**)(void))njPopMatrixExSlot)();
}
