#include "common.h"

void VecSwapXWPartyModel(void *arg0) {
    f32 temp_f1;
    temp_f1 = (f32) (s32) (*(f32 *)((u8 *)(arg0) + 0));
    (*(f32 *)((u8 *)(arg0) + 0)) = (f32) -(*(f32 *)((u8 *)(arg0) + 0xC));
    (*(f32 *)((u8 *)(arg0) + 0xC)) = temp_f1;
}
