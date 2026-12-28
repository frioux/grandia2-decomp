#include "common.h"
#include "ninja.h"
#include "field_obj.h"

/* Sets the node's angles from degrees. */
void ObjSetRotation(NJS_OBJECT *o, f32 *degrees) {
    o->ang[0] = degrees[0] * 65536.0 / 360.0;
    o->ang[1] = degrees[1] * 65536.0 / 360.0;
    o->ang[2] = degrees[2] * 65536.0 / 360.0;
}
