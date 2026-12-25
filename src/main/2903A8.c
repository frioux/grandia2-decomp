#include "common.h"
/* G: 8 */

extern s32 func_00290338(s32);
extern s32 func_00290358();
extern void func_00290B88();
extern void func_00290EB0();
extern void func_00292380();
extern void func_002938D8();
extern s32 D_00401904;
extern s8 D_00401910;
extern void func_002902D8(s32, s32);
extern void func_00290458();
extern void func_00291640();
extern void func_00293470();
extern s32 D_00401908;
extern s32 D_0040190C;

s32 func_002903A8(s32 arg0, s8 arg1) {
    s32 temp_v0;

    D_00401910 = arg1;
    D_00401904 = arg0;
    D_00401904 = func_00290358();
    func_00290EB0();
    func_00292380();
    func_002938D8();
    func_00290B88();
    temp_v0 = func_00290338(D_00401904);
    D_00401904 = temp_v0;
    return (s32) (temp_v0 - arg0) >> 4;
}

void func_00290408(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_00401908 = arg0;
    D_0040190C = arg1;
    func_00290458();
    func_00291640();
    func_00293470();
    func_002902D8(arg2, arg3);
}
