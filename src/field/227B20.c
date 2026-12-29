#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 unk20;
    s32 model;
} Actor;
extern s32 gFieldEntryBackHeading;
extern s32 gFldGuestFlyStep;
extern Actor *PartyMemberGet(s32);
extern Actor *PartyGetMemberById(s32);
extern void VecRotateY(Vec *, s32);
extern void FldObjMoveToDirect(Actor *, Vec *, s32, f32);
extern void ChrObjSetMotionNumberGuest(s32, s32);
extern void ChrObjSetFlagsGuest(s32, s32, s32);

s32 GuestFlyOffStep(Vec *from, s32 unused, s32 step) {
    Actor *leader;
    Actor *actor;
    s32 model;
    Vec pos;
    Vec offset;

    leader = PartyMemberGet(0);
    actor = PartyGetMemberById(9);
    model = actor->model;
    if (gFldGuestFlyStep == 0) {
        actor->flags |= 0x40;
        ChrObjSetFlagsGuest(model, 0x1C00, 1);
        ChrObjSetFlagsGuest(model, 0x300, 0);
        ChrObjSetMotionNumberGuest(model, 2);
    }
    pos.x = 36.601f;
    pos.y = 123.990005f;
    pos.z = -9.122f;
    VecRotateY(&pos, leader->unk20);
    pos.x += from->x;
    pos.y += from->y;
    pos.z += from->z;
    if (step == 6) {
        ChrObjSetMotionNumberGuest(model, 4);
    }
    if (step > 20) {
        offset.x = (step - 20) * 8 + 70;
        offset.y = (step - 20) * 15 + 160;
        offset.z = (step - 20) * 18 + 200;
        VecRotateY(&offset, gFieldEntryBackHeading);
        pos.x += offset.x;
        pos.y += offset.y;
        pos.z += offset.z;
        FldObjMoveToDirect(actor, &pos, 0, 80000.0f);
    } else if (step > 10) {
        offset.x = (step - 10) * 4 + 30;
        offset.y = (step - 10) * 10 + 60;
        offset.z = (step - 10) * 12 + 80;
        VecRotateY(&offset, gFieldEntryBackHeading);
        pos.x += offset.x;
        pos.y += offset.y;
        pos.z += offset.z;
        FldObjMoveToDirect(actor, &pos, 0, 80000.0f);
    } else if (step > 0) {
        offset.x = step * 3;
        offset.y = step * 6;
        offset.z = step * 8;
        VecRotateY(&offset, gFieldEntryBackHeading);
        pos.x += offset.x;
        pos.y += offset.y;
        pos.z += offset.z;
        FldObjMoveToDirect(actor, &pos, 0, 80000.0f);
    } else {
        actor->flags &= ~0x40;
        ChrObjSetFlagsGuest(model, 0x400, 0);
    }
    gFldGuestFlyStep = step;
    return 0;
}
