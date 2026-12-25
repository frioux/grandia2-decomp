#include "common.h"

extern void func_00288AD0();
extern void func_00288BB8();
extern s32 D_003F8CC4;
extern void *D_003F8BC0;
extern void *D_003F8BC4;
extern void *D_003F8BCC;
extern void *D_003F8BD0;
extern void *D_003F8BD8;
extern void *D_003F8BDC;

void func_00288330(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    void *temp_t0;

    temp_t0 = *(void **)((u8 *)(arg0) + 0x40);
    *arg1 = *(s32 *)((u8 *)(temp_t0) + 0x94);
    *arg2 = *(s32 *)((u8 *)(temp_t0) + 0x98);
    *arg3 = *(s32 *)((u8 *)(temp_t0) + 0x9C);
}

s32 func_00288350(void *arg0) {
    return **(s32 **)((u8 *)(arg0) + 0x40);
}

s32 func_00288360(void *arg0) {
    return *(s32 *)((u8 *)(*(void **)((u8 *)(arg0) + 0x40)) + 4) == 0;
}

void func_00288370(void *arg0) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)(arg0) + 0x40);
    *(s32 *)((u8 *)(temp_v0) + 0) = 0;
    *(s32 *)((u8 *)(temp_v0) + 4) = 0;
    *(s32 *)((u8 *)(temp_v0) + 8) = 0;
    *(s32 *)((u8 *)(arg0) + 8) = 0;
    *(s32 *)((u8 *)(temp_v0) + 0x80) = -1;
    *(s32 *)((u8 *)(temp_v0) + 0xAC) = 0;
    func_00288BB8();
    D_003F8CC4 = 0;
    func_00288AD0();
}

s32 func_002883B0(void) {
    if (D_003F8BC0 != 0) {
        *(s32 *)((u8 *)(D_003F8BC0) + 0x28) = 0;
    }
    if (D_003F8BCC != 0) {
        *(s32 *)((u8 *)(D_003F8BCC) + 0x28) = 0;
    }
    if (D_003F8BD8 != 0) {
        *(s32 *)((u8 *)(D_003F8BD8) + 0x28) = 0;
    }
    if (D_003F8BC4 != 0) {
        *(s32 *)((u8 *)(D_003F8BC4) + 0x28) = 0;
    }
    if (D_003F8BD0 != 0) {
        *(s32 *)((u8 *)(D_003F8BD0) + 0x28) = 0;
    }
    if (D_003F8BDC != 0) {
        *(s32 *)((u8 *)(D_003F8BDC) + 0x28) = 0;
    }
    return 1;
}
