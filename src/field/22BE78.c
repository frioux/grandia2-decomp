#include "common.h"

void ChrObjSetMotionNumberMiniGame(u8 *p, s16 value) {
    *(s16 *)(p + 0x38) = value;
}

f32 ChrObjGetMotionFrameMiniGame(u8 *p) {
    return *(f32 *)(p + 0x40);
}

void ChrObjSetMotionFrameMiniGame(u8 *p, f32 value) {
    *(f32 *)(p + 0x40) = value;
}
