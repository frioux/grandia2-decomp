#include "common.h"
#include "field_gph.h"

void ChrObjGetPositionMoveCmd(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg1) + 0) = (f32) *(f32 *)((u8 *)(arg0) + 0xC);
    *(f32 *)((u8 *)(arg1) + 4) = (f32) *(f32 *)((u8 *)(arg0) + 0x10);
    *(f32 *)((u8 *)(arg1) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0x14);
}

void ChrObjGetPositionXYZMoveCmd(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = *(f32 *)((u8 *)(arg0) + 0xC);
    *arg2 = *(f32 *)((u8 *)(arg0) + 0x10);
    *arg3 = *(f32 *)((u8 *)(arg0) + 0x14);
}

void ChrObjGetRotationVecMoveCmd(Turned18 *object, f32 *degrees) {
    degrees[0] = object->angle[0] * 360.0 / 65536.0;
    degrees[1] = object->angle[1] * 360.0 / 65536.0;
    degrees[2] = object->angle[2] * 360.0 / 65536.0;
}

void ChrObjGetRotationXYZVecMoveCmd(Turned18 *object, f32 *x, f32 *y, f32 *z) {
    *x = object->angle[0] * 360.0 / 65536.0;
    *y = object->angle[1] * 360.0 / 65536.0;
    *z = object->angle[2] * 360.0 / 65536.0;
}
