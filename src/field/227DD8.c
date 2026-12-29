#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 pad0[8];
    Vec position;
} Model;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} S227DD8Mover;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 unk20;
    Model *model;
} Actor;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Motion;

extern Actor *PartyMemberGet(s32);
extern Actor *PartyGetMemberById(s32);
extern void VecRotateY(Vec *, s32);
extern void FldObjMoveToDirect(Actor *, Vec *, s32, f32);
extern void ObjMoveToGuest(Motion *, Vec *);
extern void ChrObjSetMotionNumberGuest(Motion *, s32);
extern void ChrObjSetMotionFrameGuest(Motion *, f32);
extern void ChrObjSetFlagsGuest(Motion *, s32, s32);

void GuestPerchStep(s32 step) {
    Actor *leader = PartyMemberGet(0);
    Actor *actor = PartyGetMemberById(9);
    Motion *motion = (Motion *)actor->model;
    Vec pos;

    if (step == 0) {
        motion->unk18 = 0;
        actor->flags |= 0x40;
        ChrObjSetFlagsGuest(motion, 0x1C00, 1);
        ChrObjSetFlagsGuest(motion, 0x300, 0);
        ChrObjSetMotionFrameGuest(motion, 0.0f);
    }
    if (step < 13) {
        actor->unk20 = leader->unk20;
        pos.x = 36.601f;
        pos.y = 133.99f;
        pos.z = -9.122f;
        VecRotateY(&pos, leader->unk20);
        pos.x += leader->model->position.x;
        pos.y += leader->model->position.y;
        pos.z += leader->model->position.z;
        ObjMoveToGuest(motion, &pos);
        ChrObjSetMotionNumberGuest(motion, 5);
    } else {
        pos.x = 36.601f;
        pos.y = (step - 13) * 18 + 133.99f + 40.0f;
        pos.z = (step - 6) * 30 + -9.122f;
        VecRotateY(&pos, leader->unk20);
        pos.x += leader->model->position.x;
        pos.y += leader->model->position.y;
        pos.z += leader->model->position.z;
        FldObjMoveToDirect(actor, &pos, 0, 80000.0f);
        ChrObjSetMotionNumberGuest(motion, 3);
    }
}
