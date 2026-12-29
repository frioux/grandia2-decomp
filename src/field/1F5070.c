#include "common.h"
#include "field_gph.h"

void func_001F5070(u8 *p, s8 value) {
    *(s8 *)(p + 0x36) = value;
}

void func_001F5078(void *arg0, s32 *arg1) {
    *arg1 = (s32) *(u8 *)((u8 *)(arg0) + 0x36);
}

void ChrObjSetPositionMoveCmd(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0xC) = (f32) *(f32 *)((u8 *)(arg1) + 0);
    *(f32 *)((u8 *)(arg0) + 0x10) = (f32) *(f32 *)((u8 *)(arg1) + 4);
    *(f32 *)((u8 *)(arg0) + 0x14) = (f32) *(f32 *)((u8 *)(arg1) + 8);
}

void ChrObjSetPositionXYZMoveCmd(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    *((f32 *) (((u8 *) arg0) + 0xC)) = fparg0;
    *((f32 *) (((u8 *) arg0) + 0x10)) = fparg1;
    *((f32 *) (((u8 *) arg0) + 0x14)) = fparg2;
}

void ChrObjSetRotationVecMoveCmd(Turned18 *object, f32 *degrees) {
    object->angle[0] = degrees[0] * 65536.0 / 360.0;
    object->angle[1] = degrees[1] * 65536.0 / 360.0;
    object->angle[2] = degrees[2] * 65536.0 / 360.0;
}

void ChrObjSetRotationXYZVecMoveCmd(Turned18 *object, f32 x, f32 y, f32 z) {
    object->angle[0] = x * 65536.0 / 360.0;
    object->angle[1] = y * 65536.0 / 360.0;
    object->angle[2] = z * 65536.0 / 360.0;
}
