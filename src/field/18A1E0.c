#include "common.h"
#include "field_obj.h"
#include "ninja.h"

void ObjGetAngleD(FieldObj2 *o, s32 *ang) {
    ang[0] = o->ang[0];
    ang[1] = o->ang[1];
    ang[2] = o->ang[2];
}

void ObjGetScaleD(FieldObj2 *o, NJS_VECTOR *scl) {
    scl->x = o->scl[0];
    scl->y = o->scl[1];
    scl->z = o->scl[2];
}

void ObjGetScaleXYZD(FieldObj2 *o, f32 *x, f32 *y, f32 *z) {
    *x = o->scl[0];
    *y = o->scl[1];
    *z = o->scl[2];
}

void ObjTranslateD(FieldObj2 *o, NJS_VECTOR *d) {
    o->pos[0] += d->x;
    o->pos[1] += d->y;
    o->pos[2] += d->z;
}

void ObjTranslateXYZD(FieldObj2 *o, f32 x, f32 y, f32 z) {
    o->pos[0] += x;
    o->pos[1] += y;
    o->pos[2] += z;
}
