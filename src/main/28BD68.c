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
extern s32 D_003F8DFC;
extern SceMpegMbSlots D_003F91B8;
extern s32 D_003F8D3C;
extern s32 D_003F8D6C;
void func_00288CC8(s32);
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 pad8[2];
    s32 unk10;
    s32 unk14;
} A;
extern s32 D_004000E0;
s32 func_0028BD68(A *arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    s32 ret;

    ret = 1;
    D_003F8DFC = 1;
    D_003F91B8.slot[D_003F91B8.cur].skipped = 1;
    if (D_003F8D3C == 2) {
        arg0->unk14 = 0;
        arg0->unk10 = 0;
        arg0->unk4 = 0;
        arg0->unk0 = 0;
    }
    if (D_003F8D6C == 3) {
        *arg1 = 2;
    } else {
        *arg1 = 1;
        arg2[0] = arg2[1] = D_003F8D6C == 2;
    }
    if (D_003F8D3C == 1) {
        func_00288CC8(&D_004000E0);
        ret = 0;
    }
    *arg3 &= ~1;
    return ret;
}
