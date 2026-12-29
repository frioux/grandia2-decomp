#include "common.h"

void ChrObjSetFlagsOccOp(void *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        *((u16 *) (((u8 *) arg0) + 0x32)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x32))) | arg1);
        return;
    }
    *((u16 *) (((u8 *) arg0) + 0x32)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x32))) & (~arg1));
}

void ChrObjSetFlags2OccOp(void *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        *((u16 *) (((u8 *) arg0) + 0x38)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x38))) | arg1);
        return;
    }
    *((u16 *) (((u8 *) arg0) + 0x38)) = (u16) ((*((u16 *) (((u8 *) arg0) + 0x38))) & (~arg1));
}

void EvtAreaSetPosOccOp(void *arg0, void *arg1) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    temp_f3 = *((f32 *) (((u8 *) arg1) + 0));
    temp_f4 = *((f32 *) (((u8 *) arg1) + 4));
    temp_f5 = *((f32 *) (((u8 *) arg1) + 8));
    temp_f1 = temp_f3 - (*((f32 *) (((u8 *) arg0) + 0x14)));
    temp_f2 = temp_f4 - (*((f32 *) (((u8 *) arg0) + 0x18)));
    *((f32 *) (((u8 *) arg0) + 0x14)) = temp_f3;
    temp_f0 = temp_f5 - (*((f32 *) (((u8 *) arg0) + 0x1C)));
    *((f32 *) (((u8 *) arg0) + 0x18)) = temp_f4;
    *((f32 *) (((u8 *) arg0) + 0x1C)) = temp_f5;
    *((f32 *) (((u8 *) arg0) + 0x20)) = temp_f1;
    *((f32 *) (((u8 *) arg0) + 0x24)) = temp_f2;
    *((f32 *) (((u8 *) arg0) + 0x28)) = temp_f0;
}
