#include "common.h"
#include "ninja.h"

void ObjGetAngleC(NJS_OBJECT *o, s32 *ang) {
    ang[0] = o->ang[0];
    ang[1] = o->ang[1];
    ang[2] = o->ang[2];
}

void ObjGetScaleC(NJS_OBJECT *o, NJS_VECTOR *scl) {
    scl->x = o->scl.x;
    scl->y = o->scl.y;
    scl->z = o->scl.z;
}

void ObjGetScaleXYZC(NJS_OBJECT *o, f32 *x, f32 *y, f32 *z) {
    *x = o->scl.x;
    *y = o->scl.y;
    *z = o->scl.z;
}

void ObjTranslateC(NJS_OBJECT *o, NJS_VECTOR *d) {
    o->pos.x += d->x;
    o->pos.y += d->y;
    o->pos.z += d->z;
}

void ObjTranslateXYZC(NJS_OBJECT *o, f32 x, f32 y, f32 z) {
    o->pos.x += x;
    o->pos.y += y;
    o->pos.z += z;
}
