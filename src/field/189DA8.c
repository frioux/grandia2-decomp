#include "common.h"
#include "field_obj.h"
#include "ninja.h"

void ObjSetAlphaD(FieldObj2 *o, s8 value) {
    o->alpha = value;
}

void ObjGetAlphaD(FieldObj2 *o, s32 *alpha) {
    *alpha = o->alpha;
}

void ObjSetPositionD(FieldObj2 *o, NJS_VECTOR *pos) {
    o->pos[0] = pos->x;
    o->pos[1] = pos->y;
    o->pos[2] = pos->z;
}

void ObjSetPositionXYZD(FieldObj2 *o, f32 x, f32 y, f32 z) {
    o->pos[0] = x;
    o->pos[1] = y;
    o->pos[2] = z;
}
