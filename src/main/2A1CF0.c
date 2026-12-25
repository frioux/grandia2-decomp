#include "common.h"

extern void func_002A1B28(void *, s32, s32, void *);
extern s32 func_002A1CD0;

void func_002A1CF0(void *arg0) {
    void *temp_s1;

    temp_s1 = arg0 + 0x1E4;
    *(s32 **)((u8 *)(arg0) + 0x3C) = &func_002A1CD0;
    *(s32 *)((u8 *)(arg0) + 0x38) = 1;
    func_002A1B28(temp_s1, 4, 0, arg0);
    func_002A1B28(arg0 + 0x23C, 9, 1, arg0);
    func_002A1B28(arg0 + 0x294, 0xA, 2, arg0);
    *(void **)((u8 *)(arg0) + 0x1E0) = temp_s1;
    *(s32 *)((u8 *)(arg0) + 0x1DC) = 3;
    *(s32 *)((u8 *)(arg0) + 0x1D8) = 0;
}
