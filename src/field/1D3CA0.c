#include "common.h"

extern s32 func_00207490(s32);
extern void *D_00246D88[];

void func_001D3CA0(s32 arg0) {
    s32 temp_v0;
    *((s32 *) (((u8 *) D_00246D88[0]) + 0)) = arg0;
    if (arg0 != 0) {
        temp_v0 = func_00207490(arg0 * 0xBC);
        if (temp_v0 != 0) {
            *((s32 *) (((u8 *) D_00246D88[0]) + 4)) = temp_v0;
            return;
        }
        *((s32 *) (((u8 *) D_00246D88[0]) + 0)) = 0;
        *((s32 *) (((u8 *) D_00246D88[0]) + 4)) = 0;
    }
}
