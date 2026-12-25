#include "common.h"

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

void func_0014FAB8(Object *object) {
    Shape *shape = object->work->shape;

    (*(s32 (**)(void))0x10087C)();
    (*(s32 (**)(s32, f32, f32, f32))0x100A74)(0, shape->x, shape->y, shape->z);
    (*(s32 (**)(s32, s32))0x100924)(0, object->angle);
    (*(void (**)(s32, s32))0x10091C)(0, 0x4000);
    (*(s32 (**)(void *))0x100478)((u8 *)shape + 0x10);
    (*(s32 (**)(void))0x10080C)();
}
