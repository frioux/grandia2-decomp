#include "common.h"

typedef struct SceMpegPredArg {
    u8 data[0x1C];
} SceMpegPredArg;

typedef struct SceMpegMbSlot {
    u8 *predBuf;
    u32 blockBuf;
    s32 predSrcA[4];
    s32 predSrcB[4];
    void (*predFuncA[4])(void *);
    void (*predFuncB[4])(void *);
    SceMpegPredArg predArgA[4];
    SceMpegPredArg predArgB[4];
    u8 *dst;
    s32 predCount;
    s32 intra;
    s32 dctType;
    s32 predPending;
    s32 skipped;
} SceMpegMbSlot;
typedef struct SceMpegMbSlots {
    SceMpegMbSlot slot[2];
    s32 cur;
    s32 unk284;
} SceMpegMbSlots;
extern SceMpegMbSlots D_003F91B8;
extern s32 D_003F8CE8;
extern s32 D_003F8CEC;
extern s32 D_003F8D6C;
s32 func_0028B918(s32);
s32 func_0028B460(void);
void func_00288CC8(s32);
void func_0028A4D8(s32);
void func_0028C6D8(void);
s32 func_0028BB68(s32, s32);
extern u8 D_00400058[];
s32 func_0028B918(s32 arg0) {
    s32 n;
    s32 r;

    n = D_003F8CE8 * D_003F8CEC;
    D_003F91B8.cur = 0;
    D_003F91B8.unk284 = 0;
    if (D_003F8D6C != 3) {
        n >>= 1;
    }
    do {
        r = func_0028BB68(arg0, n);
    } while (r == 1 || r == 3);
    func_0028C6D8();
    if (func_0028B460() == 0) {
        r = 2;
    }
    while ((*(volatile u32 *)0x1000D400 >> 8) & 1) {
    }
    if (r == 0) {
        func_0028A4D8(D_003F91B8.cur == 0);
    }
    if ((u32)(r - 1) < 2) {
        func_00288CC8(D_00400058);
    }
    return r == 0;
}
