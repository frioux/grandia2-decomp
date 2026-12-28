#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 ang;
} Model1CCDA0;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0xA];
    f32 unk14;
    u8 pad18[4];
    f32 unk1C;
    s32 heading;
    Model1CCDA0 *model;
} Obj1CCDA0;

extern s32 func_001CEC80(f32 x, f32 z);

void func_001CCDA0(Obj1CCDA0 *o) {
    if (o->flags & 0x80) {
        f32 x = o->unk14;
        f32 z = o->unk1C;

        if ((*(f32 (**)(f32))0x101994)(x * x + z * z) > 0.5f) {
//{
            s32 a = func_001CEC80(x, z);
            Model1CCDA0 *m = o->model;

            o->heading = a;
            m->ang = (a - 0x8000) & 0xFFFF;
//|
            s32 a = func_001CEC80(x, z);
            s32 b = (a - 0x8000) & 0xFFFF;

            o->heading = a;
            o->model->ang = b;
//|
            o->heading = func_001CEC80(x, z);
            o->model->ang = (o->heading - 0x8000) & 0xFFFF;
//|
            s32 a = func_001CEC80(x, z);

            o->model->ang = ((o->heading = a) - 0x8000) & 0xFFFF;
//}
            return;
        }
    }
    o->model->ang = (o->heading - 0x8000) & 0xFFFF;
}
