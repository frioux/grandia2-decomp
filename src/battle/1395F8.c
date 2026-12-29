#include "common.h"
#include "battle.h"

extern u8 *btlTargetMenu;

void func_001395F8(s32 arg0) {
    void *temp_v0;

    temp_v0 = *(void **)0x1703A0;
    if (temp_v0 != 0) {
        *(s32 *)((u8 *)(temp_v0) + 0xBC) = arg0;
    }
}

void BtlTargetMenuGetPos(f32 *x, f32 *y) {
    if (btlTargetMenu == 0) {
        *x = *y = 1024.0f;
    } else {
        *x = *(f32 *)(btlTargetMenu + 0xC0);
        *y = *(f32 *)(btlTargetMenu + 0xC4);
    }
}
