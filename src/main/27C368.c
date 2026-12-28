#include "common.h"

typedef struct sceDmaEnv {
    u8 sts;
    u8 std;
    u8 mfd;
    u8 rcycle;
    u16 express;
    u16 notify;
    u16 sqwc;
    u16 tqwc;
    void *rbadr;
    u32 rbmsk;
} sceDmaEnv;
extern u8 D_003F89E8[];
extern u8 D_003F89F8[];
extern u8 D_003F8A08[];
extern sceDmaEnv D_003F8A18;
s32 func_0027C368(sceDmaEnv *env) {
    u32 ctrl = *(volatile u32 *)0x1000E000;
    u32 pcr = *(volatile u32 *)0x1000E020;
    u32 sqwc = *(volatile u32 *)0x1000E030;
    void *rbor = *(void *volatile *)0x1000E050;
    u32 rbsr = *(volatile u32 *)0x1000E040;

    if (env->sts >= 10) {
        return -1;
    }
    if (env->std >= 10) {
        return -2;
    }
    if (env->mfd >= 10) {
        return -3;
    }
    if (env->rcycle >= 7) {
        return -4;
    }
    ctrl = (ctrl & 0xFFFFFFCF) | (D_003F89E8[env->sts] << 4);
    ctrl = (ctrl & 0xFFFFFF3F) | (D_003F89F8[env->std] << 6);
    ctrl = (ctrl & 0xFFFFFFF3) | (D_003F8A08[env->mfd] << 2);
    if (env->rcycle) {
        ctrl |= 2;
        ctrl = (ctrl & 0xFFFFFCFF) | ((env->rcycle - 1) << 8);
    } else {
        ctrl &= 0xFFFFFFFD;
    }
    pcr = (env->express << 16) | env->notify;
    sqwc = (env->tqwc << 16) | env->sqwc;
    rbor = env->rbadr;
    rbsr = env->rbmsk;
    *(volatile u32 *)0x1000E000 = ctrl;
    *(volatile u32 *)0x1000E020 = pcr;
    *(volatile u32 *)0x1000E030 = sqwc;
    *(void *volatile *)0x1000E050 = rbor;
    *(volatile u32 *)0x1000E040 = rbsr;
    D_003F8A18 = *env;
    return 0;
}
