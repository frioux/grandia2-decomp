#include "common.h"
#include "field_obj.h"
#include "ninja.h"

void ObjGetPositionD(FieldObj2 *o, NJS_VECTOR *pos) {
    pos->x = o->pos[0];
    pos->y = o->pos[1];
    pos->z = o->pos[2];
}

void ObjGetPositionXYZD(FieldObj2 *o, f32 *x, f32 *y, f32 *z) {
    *x = o->pos[0];
    *y = o->pos[1];
    *z = o->pos[2];
}
