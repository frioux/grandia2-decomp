/* Score 425: 1 instructions shorter than the disc. */
#include "common.h"

typedef struct  {
    u8 pad0[0x32];
    u16 flags;
} Model1CCBE0;
typedef struct  {
    u8 pad0[4];
    s8 state;
    u8 pad5[3];
    u16 flags;
    u8 padA[0x1A];
    Model1CCBE0 *model;
    s32 unk28;
} Obj1CCBE0;
extern void func_001CB8E8(Model1CCBE0 *model, s32 motion);

void func_001CCBE0(Obj1CCBE0 *o, f32 speed) {
    Model1CCBE0 *m;
    if (o->flags & 0x40) {
        return;
    }
    if (o->state == 4) {
        if (o->unk28 != 0) {
            o->state = 1;
        }
        return;
    }
    m = o->model;
    m->flags |= 0xC00;
    if (speed < 0.1f) {
        o->state = 1;
        func_001CB8E8(m, 1);
    } else {
        do {
            if (speed < 11.99f) {
                o->state = 0x3;
                func_001CB8E8(m, 0x3);
            } else {
                o->state = 3;
                func_001CB8E8(m, 3);
            }
        }
        while (0);
    }
}
