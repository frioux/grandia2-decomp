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
extern u8 *D_003F8B90;
extern SceMpegMbSlots D_003F91B8;
void func_00288B68(void);
void func_0028B438(s32);
void func_00288B68(void) {
    func_0028B438(1);
    D_003F91B8.slot[0].predBuf =  D_003F8B90;
    D_003F91B8.slot[0].blockBuf = (u32)(D_003F8B90 + 0x1800);
    D_003F91B8.slot[1].predBuf =  D_003F8B90 + 0x1B00;
    D_003F91B8.slot[1].blockBuf = (u32)(D_003F8B90 + 0x3300);
    D_003F91B8.cur = 0;
}
