#include "common.h"
#include "slots.h"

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
void func_0018A2A0(Object18 *object, Vec *center, f32 *degrees) {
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
