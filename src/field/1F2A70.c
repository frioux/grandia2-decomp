#include "common.h"

extern s32 occsTable;
extern s32 D_00247190;
extern s32 D_00247194;
extern s32 D_00247198;

void EvtAreaGetPosOccs(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg1) + 0) = (f32) *(f32 *)((u8 *)(arg0) + 0x14);
    *(f32 *)((u8 *)(arg1) + 4) = (f32) *(f32 *)((u8 *)(arg0) + 0x18);
    *(f32 *)((u8 *)(arg1) + 8) = (f32) *(f32 *)((u8 *)(arg0) + 0x1C);
}

void EvtAreaMoveOccs(void *arg0, void *arg1) {
    f32 temp_f3;
    f32 temp_f4;
    f32 temp_f5;
    temp_f3 = *((f32 *) (((u8 *) arg1) + 0));
    temp_f4 = *((f32 *) (((u8 *) arg1) + 4));
    temp_f5 = *((f32 *) (((u8 *) arg1) + 8));
    *((f32 *) (((u8 *) arg0) + 0x20)) = temp_f3;
    *((f32 *) (((u8 *) arg0) + 0x24)) = temp_f4;
    *((f32 *) (((u8 *) arg0) + 0x14)) = (f32) ((*((f32 *) (((u8 *) arg0) + 0x14))) + temp_f3);
    *((f32 *) (((u8 *) arg0) + 0x18)) = (f32) ((*((f32 *) (((u8 *) arg0) + 0x18))) + temp_f4);
    *((f32 *) (((u8 *) arg0) + 0x28)) = temp_f5;
    *((f32 *) (((u8 *) arg0) + 0x1C)) = (f32) ((*((f32 *) (((u8 *) arg0) + 0x1C))) + temp_f5);
}

void EvtAreaClearMoveOccs(void *arg0) {
    *((s32 *) (((u8 *) arg0) + 0x20)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x24)) = 0;
    *((s32 *) (((u8 *) arg0) + 0x28)) = 0;
}

s32 func_001F2AE0(s32 arg0) {
    D_00247190 = arg0;
    occsTable = arg0;
    D_00247194 = arg0;
    D_00247198 = arg0 + 0x9800;
    return arg0 + 0x9800;
}
