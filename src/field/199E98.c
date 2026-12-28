#include "common.h"
#include "field_obj.h"
#include "ninja.h"

void func_00199E98(u8 *p, s8 value) {
    *(s8 *)(p + 0x36) = value;
}

void func_00199EA0(void *arg0, s32 *arg1) {
    *arg1 = (s32) *(u8 *)((u8 *)(arg0) + 0x36);
}

void ObjSetPositionB(FieldObj2 *o, NJS_VECTOR *pos) {
    o->pos[0] = pos->x;
    o->pos[1] = pos->y;
    o->pos[2] = pos->z;
}

void ObjSetPositionXYZB(FieldObj2 *o, f32 x, f32 y, f32 z) {
    o->pos[0] = x;
    o->pos[1] = y;
    o->pos[2] = z;
}
