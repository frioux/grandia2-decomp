#include "common.h"
#include "ninja.h"
#include "field_obj.h"

/* The same from three values. */
void ObjSetRotationXYZ(NJS_OBJECT *o, f32 x, f32 y, f32 z) {
    o->ang[0] = x * 65536.0 / 360.0;
    o->ang[1] = y * 65536.0 / 360.0;
    o->ang[2] = z * 65536.0 / 360.0;
}
