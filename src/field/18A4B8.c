#include "common.h"
#include "field_obj.h"
#include "field_obj.h"
#include "ninja.h"

void ObjScaleByD(FieldObj2 *o, NJS_VECTOR *s) {
    o->scl[0] *= s->x;
    o->scl[1] *= s->y;
    o->scl[2] *= s->z;
}

void ObjScaleByXYZD(FieldObj2 *o, f32 x, f32 y, f32 z) {
    o->scl[0] *= x;
    o->scl[1] *= y;
    o->scl[2] *= z;
}

void ObjSetMotionC(FieldModel *model, s16 motion, f32 frame) {
    model->motion = motion;
    model->frame = frame;
}
