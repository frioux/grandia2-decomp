#include "common.h"

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} S20AA70_arg0;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} S20AA70_arg1;

void func_0020AA70(S20AA70_arg0 *arg0, S20AA70_arg1 *arg1) {
    arg1->unk0 = arg0->unk14;
    arg1->unk4 = arg0->unk18;
    arg1->unk8 = arg0->unk1C;
}

typedef struct {
    u8 pad0[0x20];
    f32 unk20;
    f32 unk24;
    f32 unk28;
} S20AA90_arg0;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S20AA90_arg1;

void func_0020AA90(S20AA90_arg0 *arg0, S20AA90_arg1 *arg1) {
    arg1->unk0 = arg0->unk20;
    arg1->unk4 = arg0->unk24;
    arg1->unk8 = arg0->unk28;
}

void func_0020AAB0(S20AA90_arg0 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = arg0->unk20;
    *arg2 = arg0->unk24;
    *arg3 = arg0->unk28;
}

typedef struct {
    u8 pad0[0x8];
    f32 unk8;
    f32 unkC;
    f32 unk10;
} S20AAD0_arg0;

void func_0020AAD0(S20AAD0_arg0 *arg0, S20AA90_arg1 *arg1) {
    arg0->unk8 = (f32) (arg0->unk8 + arg1->unk0);
    arg0->unkC = (f32) (arg0->unkC + arg1->unk4);
    arg0->unk10 = (f32) (arg0->unk10 + arg1->unk8);
}

void func_0020AB08(S20AAD0_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unk8 = (f32) (arg0->unk8 + fparg0);
    arg0->unkC = (f32) (arg0->unkC + fparg1);
    arg0->unk10 = (f32) (arg0->unk10 + fparg2);
}

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    u8 pad0[8];
    Vec position;
    s32 angle[3];
} Object;

extern void func_00214738(s32);
extern void func_002148A8(Vec4 *, Vec4 *);

/* turns the object about a point, and gives it the same angles */
void func_0020AB30(Object *object, Vec *center, f32 *degrees) {
    Vec4 offset;

    offset.x = object->position.x - center->x;
    offset.y = object->position.y - center->y;
    offset.z = object->position.z - center->z;
    offset.w = 1.0f;
    func_00214738(0);
    (*(void (**)(s32)) 0x100A98)(0);
    (*(void (**)(s32, s32, s32, s32)) 0x100920)(0, degrees[0] * 65536.0 / 360.0, degrees[1] * 65536.0 / 360.0,
                                               degrees[2] * 65536.0 / 360.0);
    func_002148A8(&offset, &offset);
    object->position.x = offset.x + center->x;
    object->position.y = offset.y + center->y;
    object->position.z = offset.z + center->z;
    object->angle[0] = degrees[0] * 65536.0 / 360.0;
    object->angle[1] = degrees[1] * 65536.0 / 360.0;
    object->angle[2] = degrees[2] * 65536.0 / 360.0;
}
