#include "common.h"
#include "slots.h"

void ChrObjGetAngleMapLoad(void *arg0, void *arg1) {
    *(s32 *)((u8 *)(arg1) + 0) = (s32) *(s32 *)((u8 *)(arg0) + 0x18);
    *(s32 *)((u8 *)(arg1) + 4) = (s32) *(s32 *)((u8 *)(arg0) + 0x1C);
    *(s32 *)((u8 *)(arg1) + 8) = (s32) *(s32 *)((u8 *)(arg0) + 0x20);
}

void ChrObjGetScaleMapLoad(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg1) + 0) = (f32) *(f32 *)((u8 *)(arg0) + 0x24);
    *(f32 *)((u8 *)(arg1) + 4) = (f32) *(f32 *)((u8 *)(arg0) + 0x28);
    *(f32 *)((u8 *)(arg1) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0x2C);
}

void ChrObjGetScaleXYZMapLoad(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = *(f32 *)((u8 *)(arg0) + 0x24);
    *arg2 = *(f32 *)((u8 *)(arg0) + 0x28);
    *arg3 = *(f32 *)((u8 *)(arg0) + 0x2C);
}

void ChrObjTranslateMapLoad(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0xC) = (f32) (*(f32 *)((u8 *)(arg0) + 0xC) + *(f32 *)((u8 *)(arg1) + 0));
    *(f32 *)((u8 *)(arg0) + 0x10) = (f32) (*(f32 *)((u8 *)(arg0) + 0x10) + *(f32 *)((u8 *)(arg1) + 4));
    *(f32 *)((u8 *)(arg0) + 0x14) = (f32) (*(f32 *)((u8 *)(arg0) + 0x14) + *(f32 *)((u8 *)(arg1) + 8));
}

void ChrObjTranslateXYZMapLoad(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *(f32 *)((u8 *)(arg0) + 0xC) = (f32) (*(f32 *)((u8 *)(arg0) + 0xC) + fparg0);
    *(f32 *)((u8 *)(arg0) + 0x10) = (f32) (*(f32 *)((u8 *)(arg0) + 0x10) + fparg1);
    *(f32 *)((u8 *)(arg0) + 0x14) = (f32) (*(f32 *)((u8 *)(arg0) + 0x14) + fparg2);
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
void ChrObjOrbitVecMapLoad(Object18 *object, Vec *center, f32 *degrees) {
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
