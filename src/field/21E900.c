#include "common.h"

extern s32 *D_0023B140;
extern s32 ChrModelFindPart();
extern void *func_0021E870();
extern void *func_0021E8B0(s32);

void func_0021E900(s32 arg0) {
    s32 *var_v1;
    s32 temp_a2;
    s32 var_a1;
    temp_a2 = *D_0023B140;
    var_a1 = 0;
    if (temp_a2 > 0) {
        var_v1 = (s32 *) (((u8 *) D_0023B140) + 4);
        loop_2:
        var_a1 += 1;
        if (arg0 == var_v1) {
            *((s32 *) (((u8 *) var_v1) + 8)) = 0;
            *((s32 *) (((u8 *) var_v1) + 0)) = 0;
            return;
        }
        var_v1 += 19;
        if (var_a1 >= temp_a2) {
        } else {
            goto loop_2;
        }
    }
}

void func_0021E940(s32 arg0, s32 arg1, void *arg2) {
    s32 temp_v0;
    void *var_a1;
    temp_v0 = ChrModelFindPart();
    if (temp_v0 != 0) {
        var_a1 = func_0021E8B0(temp_v0);
        if (var_a1 == 0) {
            var_a1 = func_0021E870();
        }
        *((s32 *) (((u8 *) var_a1) + 4)) = arg0;
        *((s32 *) (((u8 *) var_a1) + 0)) = (s32) ((*((s32 *) (((u8 *) var_a1) + 0))) + 1);
        *((s32 *) (((u8 *) var_a1) + 8)) = temp_v0;
        *((void **) (((u8 *) arg2) + 0x7C)) = (void *) (var_a1 + 0xC);
        *((u16 *) (((u8 *) arg2) + 0x32)) = (u16) ((*((u16 *) (((u8 *) arg2) + 0x32))) | 0x80);
    }
}
