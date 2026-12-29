/*
 * The bird that goes with the party: coming down to the leader and taking off
 * again as a map jump is made. The lamp has the same functions, which do nothing.
 */

#include "common.h"
#include "field_gph.h"
#include "field_msg.h"
#include "field_obj.h"
#include "field_party.h"
#include "field_parts.h"
#include "slots.h"

extern s32 gFieldEntryBackHeading;
extern s32 gFldGuestFlyStep;
extern void VecRotateY(NJS_VECTOR *, s32);
extern s16 FldObjMoveToDirect(FieldActor *, NJS_VECTOR *, s32, f32);

/* where the bird sits, from the leader's place and heading */
#define PERCH_X 36.601f
#define PERCH_Z -9.122f

#define BIRD_FAST 80000.0f /* a speed that gets it there in the one frame */

#define VEC_SUFFIX Guest
#include "field_vec_funcs.h"

#define OBJ_SUFFIX Guest
#include "field_obj_funcs.h"

/* The bird comes down to the leader: step is the frames left, and at 0 it has landed. */
s32 GuestLandStep(NJS_VECTOR *from, ChrModel *unused, s32 step) {
    FieldActor *leader;
    FieldActor *bird;
    ChrModel *model;
    NJS_VECTOR pos;
    NJS_VECTOR offset;

    leader = PartyMemberGet(0);
    bird = PartyGetMemberById(PARTY_ID_BIRD);
    model = bird->model;
    if (gFldGuestFlyStep == 0) {
        bird->attr |= ACTOR_SCRIPTED;
        ChrObjSetFlags(model, CHR_MODEL_MOTION | CHR_MODEL_LOOP | CHR_MODEL_PLAYING, 1);
        ChrObjSetFlags(model, CHR_MODEL_PAUSED | CHR_MODEL_HOLD_END, 0);
        ChrObjSetMotionNumber(model, 2);
    }
    pos.x = PERCH_X;
    pos.y = 123.990005f;
    pos.z = PERCH_Z;
    VecRotateY(&pos, leader->direction);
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
        FldObjMoveToDirect(bird, &pos, 0, BIRD_FAST);
    } else if (step > 10) {
        offset.x = (step - 10) * 4 + 30;
        offset.y = (step - 10) * 10 + 60;
        offset.z = (step - 10) * 12 + 80;
        VecRotateY(&offset, gFieldEntryBackHeading);
        pos.x += offset.x;
        pos.y += offset.y;
        pos.z += offset.z;
        FldObjMoveToDirect(bird, &pos, 0, BIRD_FAST);
    } else if (step > 0) {
        offset.x = step * 3;
        offset.y = step * 6;
        offset.z = step * 8;
        VecRotateY(&offset, gFieldEntryBackHeading);
        pos.x += offset.x;
        pos.y += offset.y;
        pos.z += offset.z;
        FldObjMoveToDirect(bird, &pos, 0, BIRD_FAST);
    } else {
        bird->attr &= ~ACTOR_SCRIPTED;
        ChrObjSetFlags(model, CHR_MODEL_MOTION, 0);
    }
    gFldGuestFlyStep = step;
    return 0;
}

/* It sits on the leader for 13 frames, then flies ahead and up. */
void GuestTakeOffStep(s32 step) {
    FieldActor *leader = PartyMemberGet(0);
    FieldActor *bird = PartyGetMemberById(PARTY_ID_BIRD);
    ChrModel *model = bird->model;
    NJS_VECTOR pos;

    if (step == 0) {
        model->ang[1] = 0;
        bird->attr |= ACTOR_SCRIPTED;
        ChrObjSetFlags(model, CHR_MODEL_MOTION | CHR_MODEL_LOOP | CHR_MODEL_PLAYING, 1);
        ChrObjSetFlags(model, CHR_MODEL_PAUSED | CHR_MODEL_HOLD_END, 0);
        ChrObjSetMotionFrame(model, 0.0f);
    }
    if (step < 13) {
        bird->direction = leader->direction;
        pos.x = PERCH_X;
        pos.y = 133.99f;
        pos.z = PERCH_Z;
        VecRotateY(&pos, leader->direction);
        pos.x += leader->model->pos[0];
        pos.y += leader->model->pos[1];
        pos.z += leader->model->pos[2];
        ObjMoveTo(model, &pos);
        ChrObjSetMotionNumber(model, 5);
    } else {
        pos.x = PERCH_X;
        pos.y = (step - 13) * 18 + 133.99f + 40.0f;
        pos.z = (step - 6) * 30 + PERCH_Z;
        VecRotateY(&pos, leader->direction);
        pos.x += leader->model->pos[0];
        pos.y += leader->model->pos[1];
        pos.z += leader->model->pos[2];
        FldObjMoveToDirect(bird, &pos, 0, BIRD_FAST);
        ChrObjSetMotionNumber(model, 3);
    }
}

/* the bird follows the leader by itself again */
void GuestTakeOffEnd(void) {
    FieldActor *bird = PartyGetMemberById(PARTY_ID_BIRD);

    bird->attr &= ~ACTOR_SCRIPTED;
}

/* finds the leader and the lamp and does nothing with them */
void GuestAttachStep(void) {
    NJS_VECTOR pos;
    FieldActor *leader;
    FieldActor *lamp;

    leader = PartyMemberGet(0);
    lamp = PartyGetMemberById(PARTY_ID_LAMP);
}

void GuestAttachEnd(void) {
    FieldActor *lamp = PartyGetMemberById(PARTY_ID_LAMP);

    lamp->attr &= ~ACTOR_SCRIPTED;
}
