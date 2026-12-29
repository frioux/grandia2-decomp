#include "common.h"

void ObjSetMotionNumberAreaModel(u8 *p, s16 value) {
    *(s16 *)(p + 0x38) = value;
}

f32 ObjGetMotionFrameAreaModel(u8 *p) {
    return *(f32 *)(p + 0x40);
}

void ObjSetMotionFrameAreaModel(u8 *p, f32 value) {
    *(f32 *)(p + 0x40) = value;
}
