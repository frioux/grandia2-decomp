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
extern Actor *PartyMemberGet(s32);
extern Actor *PartyGetMemberById(s32);
extern void VecRotateY();
extern void FldObjMoveToDirect(Actor *, Vec *, s32, f32);
extern void ChrObjSetMotionNumberGuest(s32, s32);
extern void ChrObjSetFlagsGuest();

s32 func_00227B20(Vec *from, s32 unused, s32 step) {
    Actor *leader = PartyMemberGet(0);
    Actor *actor = PartyGetMemberById(9);
    s32 motion = actor->model;
    Vec pos;
    Vec offset;
    if (D_0023B2BC == 0) {
        actor->flags |= 0x40;
        ChrObjSetFlagsGuest(motion, 0x1C00, 1, actor);
        ChrObjSetFlagsGuest(motion, 0x300, 0);
        ChrObjSetMotionNumberGuest(motion, 2);
    }
    pos.x = 36.601f;
    pos.y = 123.990005f;
    pos.z = -9.122f;
    VecRotateY(&pos, leader->unk20);
    pos.x += from->x;
    pos.y += from->y;
    pos.z += from->z;
    if (step == 6) {
        ChrObjSetMotionNumberGuest(motion, 4);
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
        ChrObjSetFlagsGuest(motion, 0x400, 0);
        D_0023B2BC = step;
        return 0;
    }
    VecRotateY();
    pos.x += offset.x;
    pos.y += offset.y;
    pos.z += offset.z;
    FldObjMoveToDirect(actor, &pos, 0, 80000.0f);
    D_0023B2BC = step;
    return 0;
}
