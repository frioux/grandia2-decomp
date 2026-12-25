#include "common.h"

extern s32 func_002550C8(s32, s32, s32, s32);
extern void func_002595B0(s32, s32, s32);
extern void func_0025EB98(s32, s32 *, s32 *);
extern void func_0025F080();
extern void func_0025F088();
extern void func_0025F290(s32, s32, s32);
extern void func_0025F510();
extern void func_0025F620(s32);
extern s32 D_002B5830;
extern s32 D_002C1850;
extern s32 D_002CD870;
extern s32 D_002CEEA8;
extern s32 D_002E6E70;

void func_00250C98(s32 arg0, s32 arg1, s32 arg2) {
    /* from the permuter: the two buffer addresses have to be held in variables */
    int new_var2;
    int new_var;
    func_0025F620(0xF);
    func_0025F080();
    func_0025F290(0x8C400020, ((D_002E6E70 & 0xE0000000) | 0x0CFF0000) + 0x73BFFFE0, 0x0CFF0000);
    func_002595B0(arg0, arg1, arg2);
    func_0025F088();
    func_0025EB98(0, &D_002B5830, &D_002C1850);
    func_0025F510();
    func_0025F620(0);
    new_var = (((s32) (&D_002CD870)) & 0xFFFFFFE0) + 0x20;
    new_var2 = ((s32) (&D_002CEEA8)) & 0xFFFFFFE0;
    do {
    }
    while (func_002550C8(0x10, new_var, 0x800, new_var2 + 0x20) != 0);
}
