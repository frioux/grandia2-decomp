/* score 2020 - 8 instructions fewer than the disc, so the shape of the code differs */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct  {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 unk20;
    s32 model;
} Actor;
extern s32 D_0023B2B8;
extern s32 D_0023B2BC;
extern Actor *func_001CEE38(s32);
extern Actor *func_0020D248(s32);
extern void func_001F3510();
extern void FldObjMoveToDirect(Actor *, Vec *, s32, f32);
extern void func_002278F0(s32, s32);
extern void func_00227AD0();

s32 func_00227B20(Vec *from, s32 unused, s32 step) {
    Actor *leader = func_001CEE38(0);
    Actor *actor = func_0020D248(9);
    s32 motion = actor->model;
    Vec pos;
    Vec offset;
    if (D_0023B2BC == 0) {
        actor->flags |= 0x40;
        func_00227AD0(motion, 0x1C00, 1, actor);
        func_00227AD0(motion, 0x300, 0);
        func_002278F0(motion, 2);
    }
    pos.x = 36.601f;
    pos.y = 123.990005f;
    pos.z = -9.122f;
    func_001F3510(&pos, leader->unk20);
    pos.x += from->x;
    pos.y += from->y;
    pos.z += from->z;
    if (step == 6) {
        func_002278F0(motion, 4);
    }
    if (step > 20) {
        s32 t = step - 20;
        offset.x = (t * 8) + 70;
        offset.y = (t * 15) + 160;
        offset.z = (t * 18) + 200;
    } else
        if (step > 10) {
        s32 t = step - 10;
        offset.x = (t * 4) + 30;
        offset.y = (t * 10) + 60;
        offset.z = (t * 12) + 80;
    } else
        if (step > 0) {
        offset.x = step * 3;
        offset.y = step * 6;
        offset.z = step * 8;
    } else {
        actor->flags &= 0xFFBF;
        func_00227AD0(motion, 0x400, 0);
        D_0023B2BC = step;
        return 0;
    }
    func_001F3510();
    pos.x += offset.x;
    pos.y += offset.y;
    pos.z += offset.z;
    FldObjMoveToDirect(actor, &pos, 0, 80000.0f);
    D_0023B2BC = step;
    return 0;
}
