#include "common.h"
#include "ninja.h"

void ObjGetPositionC(NJS_OBJECT *o, NJS_VECTOR *pos) {
    pos->x = o->pos.x;
    pos->y = o->pos.y;
    pos->z = o->pos.z;
}

void ObjGetPositionXYZC(NJS_OBJECT *o, f32 *x, f32 *y, f32 *z) {
    *x = o->pos.x;
    *y = o->pos.y;
    *z = o->pos.z;
}
