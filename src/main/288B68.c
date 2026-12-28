/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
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
extern u8 *_sceMpegSprWork;
extern SceMpegMbSlots _sceMpegMbSlots;
void _sceMpegInitMbBuf(void);
void _sceMpegSetIpuMp1(s32);
void _sceMpegInitMbBuf(void) {
    _sceMpegSetIpuMp1(1);
    _sceMpegMbSlots.slot[0].predBuf = _sceMpegSprWork;
    _sceMpegMbSlots.slot[0].blockBuf = (u32)(_sceMpegSprWork + 0x1800);
    _sceMpegMbSlots.slot[1].predBuf = _sceMpegSprWork + 0x1B00;
    _sceMpegMbSlots.slot[1].blockBuf = (u32)(_sceMpegSprWork + 0x3300);
    _sceMpegMbSlots.cur = 0;
}
