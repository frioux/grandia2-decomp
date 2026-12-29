#include "common.h"

void NodeSetPosDeltaXYZCond(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2) {
    f32 *new_var;
    f32 temp_f1;
    f32 temp_f2;
    f32 *new_var2;
    temp_f1 = fparg0 - (*((f32 *) (((u8 *) arg0) + 8)));
    new_var = (f32 *) (((u8 *) arg0) + 0x50);
    *((f32 *) (((u8 *) arg0) + 0x4C)) = (f32) (fparg1 - (*((f32 *) (((u8 *) arg0) + 0xC))));
    temp_f2 = *((f32 *) (((u8 *) arg0) + 0x10));
    *new_var = (f32) (fparg2 - temp_f2);
    *((f32 *) (((u8 *) arg0) + 8)) = fparg0;
    new_var2 = (f32 *) (((u8 *) arg0) + 0x48);
    *new_var2 = temp_f1;
    *((f32 *) (((u8 *) arg0) + 0xC)) = fparg1;
    *((f32 *) (((u8 *) arg0) + 0x10)) = fparg2;
}

/* an object with its angle as three binary degrees (0x10000 to a turn) */
typedef struct {
    u8 pad0[0x14];
    s32 angle[3];
} Turned;

void ObjSetRotationVecMoveCmd(Turned *object, f32 *degrees) {
    object->angle[0] = degrees[0] * 65536.0 / 360.0;
    object->angle[1] = degrees[1] * 65536.0 / 360.0;
    object->angle[2] = degrees[2] * 65536.0 / 360.0;
}

void ObjSetRotationXYZVecMoveCmd(Turned *object, f32 x, f32 y, f32 z) {
    object->angle[0] = x * 65536.0 / 360.0;
    object->angle[1] = y * 65536.0 / 360.0;
    object->angle[2] = z * 65536.0 / 360.0;
}
