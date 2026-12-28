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
extern u32 D_003F8B98;
extern SceMpegMbSlots D_003F91B8;
void func_00288CC8(s32);
void func_0028A4D8(s32);
s32 func_0028B378(u8 *, s32, s32);
s32 func_0028B3D8(u8 *, s32);
extern u8 D_003FFFE8[];
void func_0028A4D8(s32 arg0) {
    s32 i;

    if (D_003F91B8.slot[arg0].predPending != 0) {
        for (i = 0; i < D_003F91B8.slot[arg0].predCount; i++) {
            D_003F91B8.slot[arg0].predFuncA[i](&D_003F91B8.slot[arg0].predArgA[i]);
            D_003F91B8.slot[arg0].predFuncB[i](&D_003F91B8.slot[arg0].predArgB[i]);
        }
    }
    if (D_003F91B8.slot[arg0].intra != 0 && D_003F91B8.slot[arg0].skipped != 0) {
        func_00288CC8(D_003FFFE8);
    }
    if (D_003F91B8.slot[arg0].intra != 0) {
        func_0028B3D8(D_003F91B8.slot[arg0].dst, D_003F91B8.slot[arg0].blockBuf);
    } else if (D_003F91B8.slot[arg0].skipped != 0) {
        func_0028B3D8(D_003F91B8.slot[arg0].dst, D_003F8B98);
    } else {
        func_0028B378(D_003F91B8.slot[arg0].dst, D_003F8B98, D_003F91B8.slot[arg0].blockBuf);
    }
}
