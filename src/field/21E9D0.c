#include "common.h"

extern s32 func_00216C98();
extern s32 *func_0021E8B0(s32);
extern void func_0021E900(s32 *);
struct S21EAC8;
extern void func_0021EAC8(struct S21EAC8 *);
extern s32 *D_0023B140;

typedef struct {
    u8 pad0[0x32];
    u16 unk32;
    u8 pad34[0x48];
    s32 unk7C;
} S21E9D0_arg2;

void func_0021E9D0(s32 arg0, s32 arg1, S21E9D0_arg2 *arg2) {
    s32 *temp_v0_2;
    s32 temp_v0;
    s32 temp_v1;
    temp_v0 = func_00216C98();
    if (temp_v0 != 0) {
        temp_v0_2 = func_0021E8B0(temp_v0);
        if (temp_v0_2 != 0) {
            temp_v1 = (*temp_v0_2) - 1;
            arg2->unk7C = 0;
            *temp_v0_2 = temp_v1;
            arg2->unk32 = (u16) ((arg2->unk32) & 0xFF7F);
            if (temp_v1 == 0) {
                func_0021E900(temp_v0_2);
            }
        }
    }
}

void func_0021EA40(void) {
    s32 *temp_a0;
    s32 temp_v1;
    s32 var_s0;
    s32 var_s1;
    (*((s32 (**)()) 0x10087C))();
    temp_v1 = *D_0023B140;
    if (temp_v1 > 0) {
        var_s1 = 4;
        var_s0 = temp_v1;
        do {
            temp_a0 = (s32 *) (((u8 *) D_0023B140) + var_s1);
            if ((*temp_a0) != 0) {
                func_0021EAC8((struct S21EAC8 *)temp_a0);
            }
            var_s1 += 0x4C;
            var_s0 -= 1;
        }
        while (var_s0 != 0);
    }
    (*((s32 (**)()) 0x10080C))();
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

extern s8 D_0023AF1A;
extern s32 D_0023AF54;
extern s32 D_0023AF58;
extern s8 D_0023AF4C;
extern void func_00214410(void *);
extern void FieldNodeTranslate(void *);
extern void FieldNodeRotate(void *);
extern void FieldNodeScale(void *);
extern S21EAC8Motion *func_00216FB0(S21EAC8Obj *, s16);
extern s32 FieldNodeGetMatrix(void *, void *, void *);
extern void FieldNodeGetMotionMatrix(void *, void *, void *);

void func_0021EAC8(S21EAC8 *node) {
    S21EAC8Obj *obj;
    S21EAC8Motion *motion;
    s32 mask;
    s32 found;

    obj = (S21EAC8Obj *)node->sub;
    mask = *(s32 *)((u8 *)obj + 4);
    if (obj->flags & 0x80) {
        func_00214410(obj->unk7C);
    }
    (*(s32 (**)(void))0x10087C)();
    mask = ~mask;
    if (mask & 1) {
        FieldNodeTranslate(obj->unk8);
    }
    if (mask & 2) {
        FieldNodeRotate(obj->unk14);
    }
    if (mask & 4) {
        FieldNodeScale(obj->unk20);
    }
    found = 0;
    if (obj->flags & 0x400) {
        motion = func_00216FB0(obj, obj->motion);
        found = motion != 0;
    }
    if (!found) {
        FieldNodeGetMatrix(obj->child, node->target, &node->arg);
    } else {
        D_0023AF1A = (motion->unkA.half >> 6) & 3;
        D_0023AF54 = motion->unk0;
        D_0023AF58 = motion->unk8;
        D_0023AF4C = motion->unkA.byte & 0xF;
        (*(void (**)(S21EAC8Motion *, f32))0x100970)(motion, obj->frame);
        FieldNodeGetMotionMatrix(obj->child, node->target, &node->arg);
    }
    (*(void (**)(void))0x10080C)();
}
