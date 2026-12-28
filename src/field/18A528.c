#include "common.h"
#include "field_obj.h"
#include "field_obj.h"
#include "field_obj.h"

void ObjSetMotionNumberC(FieldModel *model, s16 motion) {
    model->motion = motion;
}

f32 ObjGetMotionFrameC(FieldModel *model) {
    return model->frame;
}

void ObjSetMotionFrameC(FieldModel *model, f32 frame) {
    model->frame = frame;
}
