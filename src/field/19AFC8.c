#include "common.h"

extern void *ChrModelFindPart();

void ChrModelSetPartVisible(s32 arg0, s32 arg1, s32 arg2) {
    s32 new_var2;
    int new_var;
    void *temp_v0_2;
    if (arg0 != 0) {
        new_var = 4; /* matching quirk: keeps the two arms apart */
        new_var2 = arg2;
        if (new_var2 != 0) {
            temp_v0_2 = ChrModelFindPart();
            if (temp_v0_2 != 0) {
                *((s32 *) (((u8 *) temp_v0_2) + 4)) = (s32) ((*((s32 *) (((u8 *) temp_v0_2) + 4))) & 0xFFFFFFF7);
            }
        } else {
            temp_v0_2 = ChrModelFindPart();
            if (temp_v0_2 != 0) {
                *((s32 *) (((u8 *) temp_v0_2) + new_var)) = (s32) ((*((s32 *) (((u8 *) temp_v0_2) + new_var))) | 8);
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
extern u8 D_00236EB0[];

void ObjSetMotion(Pose *pose, s16 motion, f32 blend);
void MotionPartEventsRun(u8 *record, Pose *pose, s32 arg, f32 frame);
s32 ChrMotIsEnd(Pose *pose);
void func_00222518(s32 *a, f32 *b);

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
        func_00222518(&a, &b);
        if (b == 0.0f) {
            D_00237134 = 0;
            D_00237130++;
        }
        break;
    case 1:
        if (D_00237134 == 0) {
            ObjSetMotion(pose, 2, 0.0f);
        }
        MotionPartEventsRun(D_00236EB0, pose, arg, pose->unk40);
        if (ChrMotIsEnd(pose) == 0) {
            D_00237134++;
            break;
        }
        D_00237134 = 0;
        D_00237130++;
    case 2:
        if (D_00237134 == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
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
        if (ChrMotIsEnd(pose) == 0) {
            D_00237134++;
            break;
        }
        D_00237134 = 0;
        D_00237130++;
    case 4:
        if (D_00237134 == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        if (ChrMotIsEnd(pose) == 0) {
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
        if (ChrMotIsEnd(pose) == 0) {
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
extern u8 D_00236ED0[];
extern u8 D_00236F30[];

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
        func_00222518(&a, &b);
        if (b == 0.0f) {
            D_00237140 = 0;
            D_0023713C++;
        }
        break;
    case 1:
        if (D_00237140 == 0) {
            ObjSetMotion(pose, 2, 0.0f);
        }
        MotionPartEventsRun(D_00236ED0, pose, arg, pose->unk40);
        if (ChrMotIsEnd(pose) == 0) {
            D_00237140++;
            break;
        }
        D_00237140 = 0;
        D_0023713C++;
    case 2:
        if (D_00237140 == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        MotionPartEventsRun(D_00236F30, pose, arg, pose->unk40);
        if (ChrMotIsEnd(pose) == 0) {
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
        if (ChrMotIsEnd(pose) == 0) {
            D_00237140++;
            break;
        }
        D_00237140 = 0;
        D_0023713C++;
    case 4:
        if (D_00237140 == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        MotionPartEventsRun(D_00236F30, pose, arg, pose->unk40);
        if (ChrMotIsEnd(pose) == 0) {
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
        if (ChrMotIsEnd(pose) == 0) {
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
extern u8 D_00236F80[];
extern u8 D_00236FE8[];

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
        func_00222518(&a, &b);
        if (b == 0.0f) {
            D_0023714C = 0;
            D_00237148++;
        }
        break;
    case 1:
        if (D_0023714C == 0) {
            ObjSetMotion(pose, 2, 0.0f);
        }
        MotionPartEventsRun(D_00236F80, pose, arg, pose->unk40);
        if (ChrMotIsEnd(pose) == 0) {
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
        MotionPartEventsRun(D_00236FE8, pose, arg, pose->unk40);
        if (ChrMotIsEnd(pose) == 0) {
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
        if (ChrMotIsEnd(pose) == 0) {
            D_0023714C++;
            break;
        }
        D_0023714C = 0;
        D_00237148++;
    case 4:
        if (D_0023714C == 0) {
            ObjSetMotion(pose, 3, 0.0f);
        }
        MotionPartEventsRun(D_00236FE8, pose, arg, pose->unk40);
        if (ChrMotIsEnd(pose) == 0) {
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
        if (ChrMotIsEnd(pose) == 0) {
            D_0023714C++;
            break;
        }
        D_0023714C = 0;
        D_00237148 = 4;
        break;
    }
}
