#include "common.h"

extern void func_0028CB20(s32);
extern s32 func_0028CC38(s32);
extern void func_0028D350();
extern u32 D_003F8E00;
extern u32 D_003F9480;

s32 func_0028CE08(void) {
    D_003F8E00 = func_0028CC38(5);
    if (func_0028CC38(1) != 0) {
        D_003F9480 = func_0028CC38(1);
        func_0028CB20(7);
        func_0028D350();
    } else {
        D_003F9480 = 0;
    }
    return 0;
}
