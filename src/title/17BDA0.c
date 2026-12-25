#include "common.h"

extern s32 D_0018C850[];
extern u8 D_00187C50[];
extern void func_0017EB20(s32 a, void *b, s32 c, s32 d);

void func_0017BDA0(s32 i) {
    func_0017EB20(D_0018C850[i], D_00187C50, 0xE, 0x80);
}
