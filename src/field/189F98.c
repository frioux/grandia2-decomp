#include "common.h"
#include "field_obj.h"
#include "ninja.h"

void ObjSetAngleD(FieldObj2 *o, s32 *ang) {
    o->ang[0] = ang[0];
    o->ang[1] = ang[1];
    o->ang[2] = ang[2];
}

void ObjSetScaleD(FieldObj2 *o, NJS_VECTOR *scl) {
    o->scl[0] = scl->x;
    o->scl[1] = scl->y;
    o->scl[2] = scl->z;
}

void ObjSetScaleXYZD(FieldObj2 *o, f32 x, f32 y, f32 z) {
    o->scl[0] = x;
    o->scl[1] = y;
    o->scl[2] = z;
}
