#include "common.h"
#include "field_obj.h"

void ObjSetFlags(FieldModel *model, s32 bits, s32 on) {
    if (on != 0) {
        model->flags |= bits;
        return;
    }
    model->flags &= ~bits;
}

void ObjSetMotionFlags(FieldModel *model, s32 bits, s32 on) {
    if (on != 0) {
        model->motion |= bits;
        return;
    }
    model->motion &= ~bits;
}
