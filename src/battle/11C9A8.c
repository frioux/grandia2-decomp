#include "common.h"

extern void func_0011A2C8(void *, s32);
extern void func_0012F5B8(s32, f32);
extern s32 D_00165648[];
extern s32 D_001661B0;

void func_0011C9A8(void *arg0, s32 arg1, s32 arg2, f32 fparg0) {
    f32 var_f12;
    f32 var_f1;
    s32 temp_a1;
    var_f12 = fparg0;
    if (!((*((s32 *) (((u8 *) arg0) + 0x64))) & 2)) {
        *((s32 *) (((u8 *) arg0) + 0xA8)) = arg1;
    }
    var_f1 = 1.0f;
    while (var_f12 > 0.0f) {
        var_f12 -= var_f1;
        var_f1 += 1.0f;
    }
    *((f32 *) (((u8 *) arg0) + 0x68)) = var_f1;
    if (D_00165648[0] < 0xC) {
        *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) | 8);
    }
    func_0012F5B8(*((s32 *) (((u8 *) arg0) + 0)), var_f12);
    temp_a1 = *((s32 *) (((u8 *) arg0) + 0));
    *((s32 *) (((u8 *) arg0) + 0x60)) = (s32) ((*((s32 *) (((u8 *) arg0) + 0x60))) & 0xFFFFFFFE);
    *((f32 *) (((u8 *) arg0) + 0xC)) = 1.0f;
    if (temp_a1 < 4) {
        *((s32 *) ((temp_a1 * 4) + ((u8 *) (&D_001661B0)))) = 0;
    }
    if ((*((s32 *) (((u8 *) arg0) + 0x1C0))) & 4) {
        if ((*((s32 *) (((u8 *) arg0) + 0x48))) == 0x42) {
            if ((*((s32 *) (((u8 *) arg0) + 0x50))) > 0) {
                *((s32 *) (((u8 *) arg0) + 0x54)) = 0;
                return;
            }
            return;
        }
        goto block_17;
    }
    block_17:
    *((s32 *) (((u8 *) arg0) + 0x34)) = 0;
    *((f32 *) (((u8 *) arg0) + 0x3C)) = 0.5f;
    *((s32 *) (((u8 *) arg0) + 0x30)) = 0;
    if ((*((s32 *) (((u8 *) arg0) + 0x48))) >= 0x80) {
        *((s32 *) (((u8 *) arg0) + 0xDC)) = *((s32 *) (((u8 *) arg0) + 0x48));
        *((s32 *) (((u8 *) arg0) + 0xE0)) = (s32) (*((s32 *) (((u8 *) arg0) + 0x50)));
    }
    func_0011A2C8(arg0, arg2);
}
