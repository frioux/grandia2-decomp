#include "common.h"
#include "ninja.h"

void ObjScaleByC(NJS_OBJECT *o, NJS_VECTOR *s) {
    o->scl.x *= s->x;
    o->scl.y *= s->y;
    o->scl.z *= s->z;
}

void ObjScaleByXYZC(NJS_OBJECT *o, f32 x, f32 y, f32 z) {
    o->scl.x *= x;
    o->scl.y *= y;
    o->scl.z *= z;
}
