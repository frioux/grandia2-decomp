#include "common.h"

extern void func_00277338(void);
extern s32 movCurrentMovie;

void func_00256438(void) {
    func_00277338();
}

s32 func_00256440(void) {
    return (u32) (movCurrentMovie - 1) < 2U;
}

s32 func_00256458(void) {
    return movCurrentMovie == 2;
}

s32 func_00256470(void) {
    return movCurrentMovie;
}

extern void func_00277430(s32 *, s32 *);
void func_00256480(s32 unused, s32 *a, s32 *b) {
    func_00277430(a, b);
}

extern void func_002773A8(s32);
void func_00256490(s32 unused, s32 a) {
    func_002773A8(a);
}
