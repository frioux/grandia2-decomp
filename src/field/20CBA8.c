#include "common.h"

extern void func_002093F8(void *);
extern s32 func_00209F30(s32);
extern s8 D_00239F20;

s32 func_0020CBA8(s32 arg0) {
    func_002093F8((arg0 * 0x48) + (&D_00239F20));
    return func_00209F30(0);
}
