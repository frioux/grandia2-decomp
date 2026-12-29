#include "common.h"

void ChrObjSetMotionNumberDraw(u8 *p, s16 value) {
    *(s16 *)(p + 0x38) = value;
}

f32 ChrObjGetMotionFrameDraw(u8 *p) {
    return *(f32 *)(p + 0x40);
}

void ChrObjSetMotionFrameDraw(u8 *p, f32 value) {
    *(f32 *)(p + 0x40) = value;
}
