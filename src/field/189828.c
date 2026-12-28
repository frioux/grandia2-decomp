#include "common.h"
#include "ninja.h"

void ObjSetAngleC(NJS_OBJECT *o, s32 *ang) {
    o->ang[0] = ang[0];
    o->ang[1] = ang[1];
    o->ang[2] = ang[2];
}

void ObjSetScaleC(NJS_OBJECT *o, NJS_VECTOR *scl) {
    o->scl.x = scl->x;
    o->scl.y = scl->y;
    o->scl.z = scl->z;
}

void ObjSetScaleXYZC(NJS_OBJECT *o, f32 x, f32 y, f32 z) {
    o->scl.x = x;
    o->scl.y = y;
    o->scl.z = z;
}
