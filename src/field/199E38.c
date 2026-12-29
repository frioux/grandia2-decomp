#include "common.h"
#include "ninja.h"

void ObjScaleBy(NJS_OBJECT *o, NJS_VECTOR *s) {
    o->scl.x *= s->x;
    o->scl.y *= s->y;
    o->scl.z *= s->z;
}

void ObjScaleByXYZ(NJS_OBJECT *o, f32 x, f32 y, f32 z) {
    o->scl.x *= x;
    o->scl.y *= y;
    o->scl.z *= z;
}
