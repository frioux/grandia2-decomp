#include "common.h"
#include "field_obj.h"
#include "slots.h"

typedef struct {
    f32 x, y, z, w;
} Vec4;

void MtxPushMatrix(s32 matrix);
extern void MtxTransformFull(f32 *v, f32 *out);


/* Turns the node's position about `center` and gives it the same angles. */
void ObjOrbitTenantAiModel(FieldObj2 *obj, f32 *center, f32 *deg) {
    Vec4 v;

    v.x = obj->pos[0] - center[0];
    v.y = obj->pos[1] - center[1];
    v.z = obj->pos[2] - center[2];
    v.w = 1.0f;
    MtxPushMatrix(0);
    njUnitMatrix(0);
    njRotateXYZ(0, (s32)(deg[0] * 65536.0 / 360.0), (s32)(deg[1] * 65536.0 / 360.0),
                 (s32)(deg[2] * 65536.0 / 360.0));
    MtxTransformFull((f32 *)&v, (f32 *)&v);
    obj->pos[0] = v.x + center[0];
    obj->pos[1] = v.y + center[1];
    obj->pos[2] = v.z + center[2];
    obj->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    obj->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    obj->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}
