#include "common.h"

typedef struct {
    u8 pad0[0x32];
    u16 unk32;
} S21E748_arg0;

void func_0021E748(S21E748_arg0 *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        arg0->unk32 = (u16) ((arg0->unk32) | arg1);
        return;
    }
    arg0->unk32 = (u16) ((arg0->unk32) & (~arg1));
}

typedef struct {
    u8 pad0[0x38];
    u16 unk38;
} S21E770_arg0;

void func_0021E770(S21E770_arg0 *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        arg0->unk38 = (u16) ((arg0->unk38) | arg1);
        return;
    }
    arg0->unk38 = (u16) ((arg0->unk38) & (~arg1));
}
