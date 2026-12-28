#include "common.h"
#include "ninja.h"
#include "field_obj.h"

/* The node's angles in degrees. */
void ObjGetRotation(NJS_OBJECT *o, f32 *degrees) {
    degrees[0] = o->ang[0] * 360.0 / 65536.0;
    degrees[1] = o->ang[1] * 360.0 / 65536.0;
    degrees[2] = o->ang[2] * 360.0 / 65536.0;
}
