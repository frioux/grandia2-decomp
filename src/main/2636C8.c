#include "common.h"

extern void func_0025A3E0(void *, s32);
extern void func_002694B8(void *, void *);

void func_002636C8(void *arg0, s32 arg1, void *arg2) {
    u8 sp[64];
    func_002694B8(sp, arg2);
    func_0025A3E0(sp, arg1);
    func_002694B8(arg0, sp);
}
