#include "common.h"
#include "field_obj.h"

typedef struct {
    f32 x, y, z, w;
} Vec4;

void func_00214738(s32 matrix);
void func_002148A8(Vec4 *out, Vec4 *in);

#define matrixUnit (*(void (**)(s32))0x100A98)
#define matrixRotate (*(void (**)(s32, s32, s32, s32))0x100920)

/* Turns the node's position about `center` and gives it the same angles. */
void Node2RotateAboutPath(FieldObj2 *node, f32 *center, f32 *deg) {
    Vec4 v;

    v.x = node->pos[0] - center[0];
    v.y = node->pos[1] - center[1];
    v.z = node->pos[2] - center[2];
    v.w = 1.0f;
    func_00214738(0);
    matrixUnit(0);
    matrixRotate(0, (s32)(deg[0] * 65536.0 / 360.0), (s32)(deg[1] * 65536.0 / 360.0),
                 (s32)(deg[2] * 65536.0 / 360.0));
    func_002148A8(&v, &v);
    node->pos[0] = v.x + center[0];
    node->pos[1] = v.y + center[1];
    node->pos[2] = v.z + center[2];
    node->ang[0] = (s32)(deg[0] * 65536.0 / 360.0);
    node->ang[1] = (s32)(deg[1] * 65536.0 / 360.0);
    node->ang[2] = (s32)(deg[2] * 65536.0 / 360.0);
}
