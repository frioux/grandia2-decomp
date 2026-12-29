/*
 * A guest character that follows the party: flying off, perching and being
 * attached to someone.
 */

#include "common.h"
#include "field_parts.h"
#include "field_msg.h"
#include "slots.h"
#include "field_obj.h"
#include "field_gph.h"

typedef struct {
    u8 pad0[8];
    f32 x, y, z;
    u8 pad14[0x34];
    f32 dx, dy, dz;
} Mover;

typedef struct {
    u8 pad0[0x8];
    f32 unk8;
    f32 unkC;
    f32 unk10;
    u8 pad14[0x34];
    f32 unk48;
    f32 unk4C;
    f32 unk50;
} S226A10_arg0;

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

typedef struct {
    u8 pad0[8];
    Vec position;
} Model;

typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[0x16];
    s32 unk20;
    Model *model;
} Actor2;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} Motion2;

typedef struct {
    u8 pad0[0x8];
    u16 unk8;
} S227FE0_temp_v0;

typedef struct {
    u8 pad0[0x8];
    u16 unk8;
} S228030_temp_v0;

extern s32 gFieldEntryBackHeading;
extern s32 gFldGuestFlyStep;
extern void *PartyMemberGet(s32);
extern void *PartyGetMemberById(s32);
extern void VecRotateY(Vec *, s32);
extern void FldObjMoveToDirect(void *, Vec *, s32, f32);

#define VEC_SUFFIX Guest
#include "field_vec_funcs.h"

#define OBJ_SUFFIX Guest
#include "field_obj_funcs.h"

s32 GuestLandStep(Vec *from, s32 unused, s32 step) {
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
        ChrObjSetFlags(model, 0x1C00, 1);
        ChrObjSetFlags(model, 0x300, 0);
        ChrObjSetMotionNumber(model, 2);
    }
    pos.x = 36.601f;
    pos.y = 123.990005f;
    pos.z = -9.122f;
    VecRotateY(&pos, leader->unk20);
    pos.x += from->x;
    pos.y += from->y;
    pos.z += from->z;
    if (step == 6) {
        ChrObjSetMotionNumber(model, 4);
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
        ChrObjSetFlags(model, 0x400, 0);
    }
    gFldGuestFlyStep = step;
    return 0;
}

void GuestTakeOffStep(s32 step) {
    Actor2 *leader = PartyMemberGet(0);
    Actor2 *actor = PartyGetMemberById(9);
    Motion2 *motion = (Motion2 *)actor->model;
    Vec pos;

    if (step == 0) {
        motion->unk18 = 0;
        actor->flags |= 0x40;
        ChrObjSetFlags(motion, 0x1C00, 1);
        ChrObjSetFlags(motion, 0x300, 0);
        ChrObjSetMotionFrame(motion, 0.0f);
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
        ObjMoveTo(motion, &pos);
        ChrObjSetMotionNumber(motion, 5);
    } else {
        pos.x = 36.601f;
        pos.y = (step - 13) * 18 + 133.99f + 40.0f;
        pos.z = (step - 6) * 30 + -9.122f;
        VecRotateY(&pos, leader->unk20);
        pos.x += leader->model->position.x;
        pos.y += leader->model->position.y;
        pos.z += leader->model->position.z;
        FldObjMoveToDirect(actor, &pos, 0, 80000.0f);
        ChrObjSetMotionNumber(motion, 3);
    }
}

void GuestTakeOffEnd(void) {
    S227FE0_temp_v0 *temp_v0;

    temp_v0 = PartyGetMemberById(9);
    temp_v0->unk8 = (u16) (temp_v0->unk8 & 0xFFBF);
}

void GuestAttachStep(void) {
    volatile unsigned int pad;
    PartyMemberGet(0);
    PartyGetMemberById(8);
    asm("");
}

void GuestAttachEnd(void) {
    S228030_temp_v0 *temp_v0;

    temp_v0 = PartyGetMemberById(8);
    temp_v0->unk8 = (u16) (temp_v0->unk8 & 0xFFBF);
}
