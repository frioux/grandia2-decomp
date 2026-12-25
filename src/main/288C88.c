#include "common.h"

extern void printf(s32 *, s32);
extern s32 D_003FFE38;
extern void func_00288CC8(void *);
extern void func_0029C0D0(void *, s32, s32);

void func_00288C88(s32 arg0) {
    printf(&D_003FFE38, arg0);
}

void func_00288C98(s32 arg0, s32 arg1) {
    u8 sp[256];
    func_0029C0D0(sp, arg0, arg1);
    func_00288CC8(sp);
}
