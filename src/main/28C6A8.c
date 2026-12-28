#include "common.h"

extern s32 D_003F8BE4;
extern s32 D_003F94C8[16];

void func_0028C6A8(u32 arg0) {
    *(volatile u32 *)0x10002000 = arg0;
    D_003F8BE4 = D_003F94C8[arg0 >> 28];
}
