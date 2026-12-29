#include "common.h"
#include "slots.h"

extern s32 ChrModelFindPart();
extern s32 *PartTexFind(s32);
extern void PartTexRelease(s32 *);
struct S21EAC8;
extern void PartTexUpdate(struct S21EAC8 *);
extern s32 *gPartTexTable;

typedef struct {
    u8 pad0[0x32];
    u16 unk32;
    u8 pad34[0x48];
    s32 unk7C;
} S21E9D0_arg2;

void PartTexDetach(s32 arg0, s32 arg1, S21E9D0_arg2 *arg2) {
    s32 *temp_v0_2;
    s32 temp_v0;
    s32 temp_v1;
    temp_v0 = ChrModelFindPart();
    if (temp_v0 != 0) {
        temp_v0_2 = PartTexFind(temp_v0);
        if (temp_v0_2 != 0) {
            temp_v1 = (*temp_v0_2) - 1;
            arg2->unk7C = 0;
            *temp_v0_2 = temp_v1;
            arg2->unk32 = (u16) ((arg2->unk32) & 0xFF7F);
            if (temp_v1 == 0) {
                PartTexRelease(temp_v0_2);
            }
        }
    }
}

void PartTexUpdateAll(void) {
    s32 *temp_a0;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s1;
    (*((s32 (**)()) njPushMatrixExSlot))();
    temp_v1 = *gPartTexTable;
    if (temp_v1 > 0) {
        var_s1 = 4;
        var_s0 = temp_v1;
        do {
            temp_a0 = (s32 *) (((u8 *) gPartTexTable) + var_s1);
            if ((*temp_a0) != 0) {
                PartTexUpdate((struct S21EAC8 *)temp_a0);
            }
            var_s1 += 0x4C;
            var_s0 -= 1;
        }
        while (var_s0 != 0);
    }
    (*((s32 (**)()) njPopMatrixExSlot))();
}

typedef struct {
    u8 pad0[8];
    u8 unk8[0xC];
    u8 unk14[0xC];
    u8 unk20[0xC];
    void *child;
    u8 pad30[2];
    u16 flags;
    u8 pad34[4];
    s16 motion;
    u8 pad3A[6];
    f32 frame;
    u8 pad44[0x38];
    void *unk7C;
} S21EAC8Obj;

typedef struct {
    S21EAC8Obj *obj;
    s32 mask;
} S21EAC8Sub;

typedef struct S21EAC8 {
    s32 unk0;
    S21EAC8Sub *sub;
    void *target;
    s32 arg;
} S21EAC8;

typedef struct {
    s32 unk0;
    u8 pad4[4];
    u16 unk8;
    union {
        u16 half;
        u8 byte;
    } unkA;
} S21EAC8Motion;

extern s8 gModelMotionInterp;
extern s32 gModelMotionData;
extern s32 gModelMotionType;
extern s8 gModelMotionElements;
extern void MtxLoad(void *);
extern void MtxTranslateVec(void *);
extern void MtxRotateVec(void *);
extern void MtxScaleV(void *);
extern S21EAC8Motion *ChrModelGetMotion(S21EAC8Obj *, s16);
extern s32 FieldNodeGetMatrix(void *, void *, void *);
extern void FieldNodeGetMotionMatrix(void *, void *, void *);

void PartTexUpdate(S21EAC8 *node) {
    S21EAC8Obj *obj;
    S21EAC8Motion *motion;
    s32 mask;
    s32 found;

    obj = (S21EAC8Obj *)node->sub;
    mask = *(s32 *)((u8 *)obj + 4);
    if (obj->flags & 0x80) {
        MtxLoad(obj->unk7C);
    }
    njPushMatrixEx();
    mask = ~mask;
    if (mask & 1) {
        MtxTranslateVec(obj->unk8);
    }
    if (mask & 2) {
        MtxRotateVec(obj->unk14);
    }
    if (mask & 4) {
        MtxScaleV(obj->unk20);
    }
    found = 0;
    if (obj->flags & 0x400) {
        motion = ChrModelGetMotion(obj, obj->motion);
        found = motion != 0;
    }
    if (!found) {
        FieldNodeGetMatrix(obj->child, node->target, &node->arg);
    } else {
        gModelMotionInterp = (motion->unkA.half >> 6) & 3;
        gModelMotionData = motion->unk0;
        gModelMotionType = motion->unk8;
        gModelMotionElements = motion->unkA.byte & 0xF;
        njSetCnkMotion(motion, obj->frame);
        FieldNodeGetMotionMatrix(obj->child, node->target, &node->arg);
    }
    njPopMatrixEx();
}
