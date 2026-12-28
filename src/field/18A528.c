#include "common.h"

void ObjSetMotionNumberC(u8 *p, s16 value) {
    *(s16 *)(p + 0x38) = value;
}

f32 ObjGetMotionFrameC(u8 *p) {
    return *(f32 *)(p + 0x40);
}

void ObjSetMotionFrameC(u8 *p, f32 value) {
    *(f32 *)(p + 0x40) = value;
}
