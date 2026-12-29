#include "common.h"

extern s32 FldObjGet(s16);
extern s32 ChrModelSwapTexture(s32, u32, s32);

void OccFrameAnimBackward(void *arg0) {
    s32 temp_a0;
    u32 temp_a1;
    void *temp_s0;

    temp_s0 = arg0 + 0x20;
    temp_a0 = FldObjGet((*(s16 *)((u8 *)(arg0) + 0x20)));
    if ((*(s16 *)((u8 *)(temp_s0) + 0x1C)) > 0) {
        (*(s16 *)((u8 *)(temp_s0) + 0x1C)) = (s16) ((u16) (*(s16 *)((u8 *)(temp_s0) + 0x1C)) - 1);
        (*(s16 *)((u8 *)(arg0) + 0)) = 1;
        return;
    }
    temp_a1 = (*(u32 *)((u8 *)(temp_s0) + 0x18));
    if ((u32) (*(u32 *)((u8 *)(temp_s0) + 0x10)) < temp_a1) {
        (*(s16 *)((u8 *)(temp_s0) + 0x1C)) = (s16) (*(u16 *)((u8 *)(temp_s0) + 2));
        ChrModelSwapTexture(temp_a0, temp_a1, temp_a1 - 1);
        (*(s16 *)((u8 *)(arg0) + 0)) = 1;
        (*(u32 *)((u8 *)(temp_s0) + 0x18)) = (u32) ((*(u32 *)((u8 *)(temp_s0) + 0x18)) - 1);
        return;
    }
    (*(s16 *)((u8 *)(arg0) + 0)) = 0;
}
