#include "common.h"
#include "field_motion.h"
#include "field_party.h"

typedef struct {
    s32 unk0;
    u32 flags;
} ModelPart;

#define PART_HIDDEN 8

ModelPart *ChrModelFindPart(void *model, s32 part);

/* Shows or hides a part of a model. */
void ChrModelSetPartVisible(void *model, s32 part, s32 show) {
    ModelPart *found;

    if (model != NULL) {
        if (show != 0) {
            found = ChrModelFindPart(model, part);
            if (found != NULL) {
                found->flags &= ~PART_HIDDEN;
            }
        } else {
            found = ChrModelFindPart(model, part);
            if (found != NULL) {
                found->flags |= PART_HIDDEN;
            }
        }
    }
}

extern u32 gPartyPickMotionAPhase; /* the phase of the first motion */
extern s32 gPartyPickMotionAFrames; /* frames into the phase */
extern s32 gPartyPickMotionALoops; /* times the phase has played */
extern PartEvent gPartyPickMotionAEvents[];

void ObjSetMotion(FieldActorModel *pose, s16 motion, f32 blend);
s32 ChrMotIsEnd(FieldActorModel *pose);
void FadeGet(s32 *a, f32 *b);

/* Plays motions 1, 2, 3 (three times), 4, 3 (four times), 4 on `pose` and then
 * repeats the last two. `state` 0 starts over. */
void PartyPickMotionA(s32 state, FieldActorModel *pose, s32 arg) {
    s32 a;
    f32 b;

    if (state == 0) {
        gPartyPickMotionAPhase = 0;
        gPartyPickMotionAFrames = 0;
    }
    switch (gPartyPickMotionAPhase) {
    case 0:
        if (gPartyPickMotionAFrames == 0) {
            ObjSetMotion(pose, 1, 0.0f);
        }
        gPartyPickMotionAFrames++;
        FadeGet(&a, &b);
        if (b == 0.0f) {
            gPartyPickMotionAFrames = 0;
            gPartyPickMotionAPhase++;
        }
        break;
    case 1:
        if (gPartyPickMotionAFrames == 0) {
            ObjSetMotion(pose, 2, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionAEvents, pose->frame, pose, arg);
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionAFrames++;
            break;
        }
        gPartyPickMotionAFrames = 0;
        gPartyPickMotionAPhase++;
    case 2:
        if (gPartyPickMotionAFrames == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionAFrames++;
            break;
        }
        if (gPartyPickMotionALoops < 2) {
            gPartyPickMotionALoops++;
            break;
        }
        gPartyPickMotionALoops = 0;
        gPartyPickMotionAFrames = 0;
        gPartyPickMotionAPhase++;
    case 3:
        if (gPartyPickMotionAFrames == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionAFrames++;
            break;
        }
        gPartyPickMotionAFrames = 0;
        gPartyPickMotionAPhase++;
    case 4:
        if (gPartyPickMotionAFrames == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionAFrames++;
            break;
        }
        if (gPartyPickMotionALoops < 3) {
            gPartyPickMotionALoops++;
            break;
        }
        gPartyPickMotionALoops = 0;
        gPartyPickMotionAFrames = 0;
        gPartyPickMotionAPhase++;
    case 5:
        if (gPartyPickMotionAFrames == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionAFrames++;
            break;
        }
        gPartyPickMotionAFrames = 0;
        gPartyPickMotionAPhase = 4;
        break;
    }
}

extern u32 gPartyPickMotionBPhase; /* the phase of the second motion */
extern s32 gPartyPickMotionBFrames;
extern s32 gPartyPickMotionBLoops;
extern PartEvent gPartyPickMotionBEvents2[];
extern PartEvent gPartyPickMotionBEvents3[];

/* As PartyPickMotionA, with the second records and state. */
void PartyPickMotionB(s32 state, FieldActorModel *pose, s32 arg) {
    s32 a;
    f32 b;

    if (state == 0) {
        gPartyPickMotionBPhase = 0;
        gPartyPickMotionBFrames = 0;
    }
    switch (gPartyPickMotionBPhase) {
    case 0:
        if (gPartyPickMotionBFrames == 0) {
            ObjSetMotion(pose, 1, 0.0f);
        }
        gPartyPickMotionBFrames++;
        FadeGet(&a, &b);
        if (b == 0.0f) {
            gPartyPickMotionBFrames = 0;
            gPartyPickMotionBPhase++;
        }
        break;
    case 1:
        if (gPartyPickMotionBFrames == 0) {
            ObjSetMotion(pose, 2, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionBEvents2, pose->frame, pose, arg);
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionBFrames++;
            break;
        }
        gPartyPickMotionBFrames = 0;
        gPartyPickMotionBPhase++;
    case 2:
        if (gPartyPickMotionBFrames == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionBEvents3, pose->frame, pose, arg);
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionBFrames++;
            break;
        }
        if (gPartyPickMotionBLoops < 2) {
            gPartyPickMotionBLoops++;
            break;
        }
        gPartyPickMotionBLoops = 0;
        gPartyPickMotionBFrames = 0;
        gPartyPickMotionBPhase++;
    case 3:
        if (gPartyPickMotionBFrames == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionBFrames++;
            break;
        }
        gPartyPickMotionBFrames = 0;
        gPartyPickMotionBPhase++;
    case 4:
        if (gPartyPickMotionBFrames == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionBEvents3, pose->frame, pose, arg);
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionBFrames++;
            break;
        }
        if (gPartyPickMotionBLoops < 3) {
            gPartyPickMotionBLoops++;
            break;
        }
        gPartyPickMotionBLoops = 0;
        gPartyPickMotionBFrames = 0;
        gPartyPickMotionBPhase++;
    case 5:
        if (gPartyPickMotionBFrames == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionBFrames++;
            break;
        }
        gPartyPickMotionBFrames = 0;
        gPartyPickMotionBPhase = 4;
        break;
    }
}

extern u32 gPartyPickMotionCPhase; /* the phase of the third motion */
extern s32 gPartyPickMotionCFrames;
extern s32 gPartyPickMotionCLoops;
extern PartEvent gPartyPickMotionCEvents2[];
extern PartEvent gPartyPickMotionCEvents3[];

/* As PartyPickMotionA, with the third records and state. */
void PartyPickMotionC(s32 state, FieldActorModel *pose, s32 arg) {
    s32 a;
    f32 b;

    if (state == 0) {
        gPartyPickMotionCPhase = 0;
        gPartyPickMotionCFrames = 0;
    }
    switch (gPartyPickMotionCPhase) {
    case 0:
        if (gPartyPickMotionCFrames == 0) {
            ObjSetMotion(pose, 1, 0.0f);
        }
        gPartyPickMotionCFrames++;
        FadeGet(&a, &b);
        if (b == 0.0f) {
            gPartyPickMotionCFrames = 0;
            gPartyPickMotionCPhase++;
        }
        break;
    case 1:
        if (gPartyPickMotionCFrames == 0) {
            ObjSetMotion(pose, 2, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionCEvents2, pose->frame, pose, arg);
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionCFrames++;
            break;
        }
        gPartyPickMotionCLoops = 0;
        gPartyPickMotionCFrames = 0;
        gPartyPickMotionCPhase++;
    case 2:
        if (gPartyPickMotionCFrames == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionCEvents3, pose->frame, pose, arg);
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionCFrames++;
            break;
        }
        if (gPartyPickMotionCLoops < 2) {
            gPartyPickMotionCLoops++;
            break;
        }
        gPartyPickMotionCLoops = 0;
        gPartyPickMotionCFrames = 0;
        gPartyPickMotionCPhase++;
    case 3:
        if (gPartyPickMotionCFrames == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionCFrames++;
            break;
        }
        gPartyPickMotionCFrames = 0;
        gPartyPickMotionCPhase++;
    case 4:
        if (gPartyPickMotionCFrames == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        MotionPartEventsRun(gPartyPickMotionCEvents3, pose->frame, pose, arg);
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionCFrames++;
            break;
        }
        if (gPartyPickMotionCLoops < 3) {
            gPartyPickMotionCLoops++;
            break;
        }
        gPartyPickMotionCLoops = 0;
        gPartyPickMotionCFrames = 0;
        gPartyPickMotionCPhase++;
    case 5:
        if (gPartyPickMotionCFrames == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
            gPartyPickMotionCFrames++;
            break;
        }
        gPartyPickMotionCFrames = 0;
        gPartyPickMotionCPhase = 4;
        break;
    }
}
