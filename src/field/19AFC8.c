#include "common.h"
#include "field_motion.h"

typedef struct {
    s32 unk0;
    u32 flags;
} ModelPart;

#define PART_HIDDEN 8

ModelPart *func_00216C98(void *model, s32 part);

/* Shows or hides a part of a model. */
void ModelShowPart(void *model, s32 part, s32 show) {
    ModelPart *found;

    if (model != NULL) {
        if (show != 0) {
            found = func_00216C98(model, part);
            if (found != NULL) {
                found->flags &= ~PART_HIDDEN;
            }
        } else {
            found = func_00216C98(model, part);
            if (found != NULL) {
                found->flags |= PART_HIDDEN;
            }
        }
    }
}

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
} Pose;

extern u32 D_00237130; /* the phase of the first motion */
extern s32 D_00237134; /* frames into the phase */
extern s32 D_00237138; /* times the phase has played */
extern PartEvent D_00236EB0[];

void ObjSetMotion(Pose *pose, s16 motion, f32 blend);
s32 func_00216D88(Pose *pose);
void FadeGet(s32 *a, f32 *b);

/* Plays motions 1, 2, 3 (three times), 4, 3 (four times), 4 on `pose` and then
 * repeats the last two. `state` 0 starts over. */
void PartyPickMotionA(s32 state, Pose *pose, s32 arg) {
    s32 a;
    f32 b;

    if (state == 0) {
        D_00237130 = 0;
        D_00237134 = 0;
    }
    switch (D_00237130) {
    case 0:
        if (D_00237134 == 0) {
            ObjSetMotion(pose, 1, 0.0f);
        }
        D_00237134++;
        FadeGet(&a, &b);
        if (b == 0.0f) {
            D_00237134 = 0;
            D_00237130++;
        }
        break;
    case 1:
        if (D_00237134 == 0) {
            ObjSetMotion(pose, 2, 0.0f);
        }
        MotionPlayPartEvents(D_00236EB0, pose->unk40, pose, arg);
        if (func_00216D88(pose) == 0) {
            D_00237134++;
            break;
        }
        D_00237134 = 0;
        D_00237130++;
    case 2:
        if (D_00237134 == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        if (func_00216D88(pose) == 0) {
            D_00237134++;
            break;
        }
        if (D_00237138 < 2) {
            D_00237138++;
            break;
        }
        D_00237138 = 0;
        D_00237134 = 0;
        D_00237130++;
    case 3:
        if (D_00237134 == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (func_00216D88(pose) == 0) {
            D_00237134++;
            break;
        }
        D_00237134 = 0;
        D_00237130++;
    case 4:
        if (D_00237134 == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        if (func_00216D88(pose) == 0) {
            D_00237134++;
            break;
        }
        if (D_00237138 < 3) {
            D_00237138++;
            break;
        }
        D_00237138 = 0;
        D_00237134 = 0;
        D_00237130++;
    case 5:
        if (D_00237134 == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (func_00216D88(pose) == 0) {
            D_00237134++;
            break;
        }
        D_00237134 = 0;
        D_00237130 = 4;
        break;
    }
}

extern u32 D_0023713C; /* the phase of the second motion */
extern s32 D_00237140;
extern s32 D_00237144;
extern PartEvent D_00236ED0[];
extern PartEvent D_00236F30[];

/* As PartyPickMotionA, with the second records and state. */
void PartyPickMotionB(s32 state, Pose *pose, s32 arg) {
    s32 a;
    f32 b;

    if (state == 0) {
        D_0023713C = 0;
        D_00237140 = 0;
    }
    switch (D_0023713C) {
    case 0:
        if (D_00237140 == 0) {
            ObjSetMotion(pose, 1, 0.0f);
        }
        D_00237140++;
        FadeGet(&a, &b);
        if (b == 0.0f) {
            D_00237140 = 0;
            D_0023713C++;
        }
        break;
    case 1:
        if (D_00237140 == 0) {
            ObjSetMotion(pose, 2, 0.0f);
        }
        MotionPlayPartEvents(D_00236ED0, pose->unk40, pose, arg);
        if (func_00216D88(pose) == 0) {
            D_00237140++;
            break;
        }
        D_00237140 = 0;
        D_0023713C++;
    case 2:
        if (D_00237140 == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        MotionPlayPartEvents(D_00236F30, pose->unk40, pose, arg);
        if (func_00216D88(pose) == 0) {
            D_00237140++;
            break;
        }
        if (D_00237144 < 2) {
            D_00237144++;
            break;
        }
        D_00237144 = 0;
        D_00237140 = 0;
        D_0023713C++;
    case 3:
        if (D_00237140 == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (func_00216D88(pose) == 0) {
            D_00237140++;
            break;
        }
        D_00237140 = 0;
        D_0023713C++;
    case 4:
        if (D_00237140 == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        MotionPlayPartEvents(D_00236F30, pose->unk40, pose, arg);
        if (func_00216D88(pose) == 0) {
            D_00237140++;
            break;
        }
        if (D_00237144 < 3) {
            D_00237144++;
            break;
        }
        D_00237144 = 0;
        D_00237140 = 0;
        D_0023713C++;
    case 5:
        if (D_00237140 == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (func_00216D88(pose) == 0) {
            D_00237140++;
            break;
        }
        D_00237140 = 0;
        D_0023713C = 4;
        break;
    }
}

extern u32 D_00237148; /* the phase of the third motion */
extern s32 D_0023714C;
extern s32 D_00237150;
extern PartEvent D_00236F80[];
extern PartEvent D_00236FE8[];

/* As PartyPickMotionA, with the third records and state. */
void PartyPickMotionC(s32 state, Pose *pose, s32 arg) {
    s32 a;
    f32 b;

    if (state == 0) {
        D_00237148 = 0;
        D_0023714C = 0;
    }
    switch (D_00237148) {
    case 0:
        if (D_0023714C == 0) {
            ObjSetMotion(pose, 1, 0.0f);
        }
        D_0023714C++;
        FadeGet(&a, &b);
        if (b == 0.0f) {
            D_0023714C = 0;
            D_00237148++;
        }
        break;
    case 1:
        if (D_0023714C == 0) {
            ObjSetMotion(pose, 2, 0.0f);
        }
        MotionPlayPartEvents(D_00236F80, pose->unk40, pose, arg);
        if (func_00216D88(pose) == 0) {
            D_0023714C++;
            break;
        }
        D_00237150 = 0;
        D_0023714C = 0;
        D_00237148++;
    case 2:
        if (D_0023714C == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        MotionPlayPartEvents(D_00236FE8, pose->unk40, pose, arg);
        if (func_00216D88(pose) == 0) {
            D_0023714C++;
            break;
        }
        if (D_00237150 < 2) {
            D_00237150++;
            break;
        }
        D_00237150 = 0;
        D_0023714C = 0;
        D_00237148++;
    case 3:
        if (D_0023714C == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (func_00216D88(pose) == 0) {
            D_0023714C++;
            break;
        }
        D_0023714C = 0;
        D_00237148++;
    case 4:
        if (D_0023714C == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        MotionPlayPartEvents(D_00236FE8, pose->unk40, pose, arg);
        if (func_00216D88(pose) == 0) {
            D_0023714C++;
            break;
        }
        if (D_00237150 < 3) {
            D_00237150++;
            break;
        }
        D_00237150 = 0;
        D_0023714C = 0;
        D_00237148++;
    case 5:
        if (D_0023714C == 0) {
            ObjSetMotion(pose, 4, 0.0f);
        }
        if (func_00216D88(pose) == 0) {
            D_0023714C++;
            break;
        }
        D_0023714C = 0;
        D_00237148 = 4;
        break;
    }
}
