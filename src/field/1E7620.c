#include "common.h"

void ChrObjSetMotionNumberOccOp(u8 *p, s16 value) {
    *(s16 *)(p + 0x38) = value;
}

f32 ChrObjGetMotionFrameOccOp(u8 *p) {
    return *(f32 *)(p + 0x40);
}

void ChrObjSetMotionFrameOccOp(u8 *p, f32 value) {
    *(f32 *)(p + 0x40) = value;
}
