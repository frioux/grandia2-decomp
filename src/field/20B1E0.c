#include "common.h"
#include "slots.h"

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} S20B1E0_arg0;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} S20B1E0_arg1;

void ChrObjGetAngleParty(S20B1E0_arg0 *arg0, S20B1E0_arg1 *arg1) {
    arg1->unk0 = arg0->unk18;
    arg1->unk4 = arg0->unk1C;
    arg1->unk8 = arg0->unk20;
}

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} S20B200_arg0;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} S20B200_arg1;

void ChrObjGetScaleParty(S20B200_arg0 *arg0, S20B200_arg1 *arg1) {
    arg1->unk0 = arg0->unk24;
    arg1->unk4 = arg0->unk28;
    arg1->unk8 = arg0->unk2C;
}

void ChrObjGetScaleXYZParty(S20B200_arg0 *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = arg0->unk24;
    *arg2 = arg0->unk28;
    *arg3 = arg0->unk2C;
}

typedef struct {
    u8 pad0[0xC];
    f32 unkC;
    f32 unk10;
    f32 unk14;
} S20B240_arg0;

void ChrObjTranslateParty(S20B240_arg0 *arg0, S20B200_arg1 *arg1) {
    arg0->unkC = (f32) (arg0->unkC + arg1->unk0);
    arg0->unk10 = (f32) (arg0->unk10 + arg1->unk4);
    arg0->unk14 = (f32) (arg0->unk14 + arg1->unk8);
}

void ChrObjTranslateXYZParty(S20B240_arg0 *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    arg0->unkC = (f32) (arg0->unkC + fparg0);
    arg0->unk10 = (f32) (arg0->unk10 + fparg1);
    arg0->unk14 = (f32) (arg0->unk14 + fparg2);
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
    u8 pad0[0xC];
    Vec position;
    s32 angle[3];
} Object18;

extern void MtxPushMatrix(s32);
extern void MtxTransformFull(Vec4 *, Vec4 *);

/* turns the object about a point, and gives it the same angles */
void ChrObjOrbitVecParty(Object18 *object, Vec *center, f32 *degrees) {
    Vec4 offset;

    offset.x = object->position.x - center->x;
    offset.y = object->position.y - center->y;
    offset.z = object->position.z - center->z;
    offset.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, degrees[0] * 65536.0 / 360.0, degrees[1] * 65536.0 / 360.0,
                                               degrees[2] * 65536.0 / 360.0);
    MtxTransformFull(&offset, &offset);
    object->position.x = offset.x + center->x;
    object->position.y = offset.y + center->y;
    object->position.z = offset.z + center->z;
    object->angle[0] = degrees[0] * 65536.0 / 360.0;
    object->angle[1] = degrees[1] * 65536.0 / 360.0;
    object->angle[2] = degrees[2] * 65536.0 / 360.0;
}
