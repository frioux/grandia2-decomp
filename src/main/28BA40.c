#include "common.h"

extern void func_00288C98(s32 *, s32);
extern void func_00288CC8(s32 *);
extern s32 func_0028B808();
extern s32 func_0028C9E8(s32);
extern void func_0028CB20(s32);
extern void func_0028CDA0();
extern s32 func_0028CE08();
extern s32 D_003F8CC8;
extern s32 D_003F8CE8;
extern s32 D_003F8DFC;

s32 func_0028BA40(s32 arg0, s32 *arg1, s32 *arg2, void *arg3) {
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    D_003F8CC8 = 0;
    func_0028CDA0();
    temp_v0 = func_0028C9E8(0x20);
    if (((u32) (temp_v0 - 0x101)) >= 0xAFU) {
        func_00288C98(STR_00400078, temp_v0);
        return 2;
    }
    func_0028CB20(0x20);
    temp_s2 = func_0028CE08();
    temp_v0_2 = func_0028B808();
    *arg2 = temp_v0_2;
    if (D_003F8CC8 != 0) {
        func_00288CC8(STR_004000A0);
        return 1;
    }
    *arg1 = (((((temp_s2 << 7) + (temp_v0 & 0xFF)) - 1) * D_003F8CE8) + temp_v0_2) - 1;
    *arg2 = 1;
    D_003F8DFC = 1;
    *((s32 *) (((u8 *) arg3) + 0x14)) = 0;
    *((s32 *) (((u8 *) arg3) + 0x10)) = 0;
    *((s32 *) (((u8 *) arg3) + 4)) = 0;
    *((s32 *) (((u8 *) arg3) + 0)) = 0;
    *((s32 *) (((u8 *) arg3) + 0x1C)) = 0;
    *((s32 *) (((u8 *) arg3) + 0x18)) = 0;
    *((s32 *) (((u8 *) arg3) + 0xC)) = 0;
    *((s32 *) (((u8 *) arg3) + 8)) = 0;
    return 0;
}
