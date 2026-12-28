/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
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
extern u32 _sceMpegSprPred;
extern SceMpegMbSlots _sceMpegMbSlots;
void _sceMpegError(s32);
void _sceMpegFinishMacroblock(s32);
s32 _addBlock(u8 *, s32, s32);
s32 func_0028B3D8(u8 *, s32);
extern u8 _sceMpegIntraSkipMbStr[];
void _sceMpegFinishMacroblock(s32 arg0) {
    s32 i;

    if (_sceMpegMbSlots.slot[arg0].predPending != 0) {
        for (i = 0; i < _sceMpegMbSlots.slot[arg0].predCount; i++) {
            _sceMpegMbSlots.slot[arg0].predFuncA[i](&_sceMpegMbSlots.slot[arg0].predArgA[i]);
            _sceMpegMbSlots.slot[arg0].predFuncB[i](&_sceMpegMbSlots.slot[arg0].predArgB[i]);
        }
    }
    if (_sceMpegMbSlots.slot[arg0].intra != 0 && _sceMpegMbSlots.slot[arg0].skipped != 0) {
        _sceMpegError(_sceMpegIntraSkipMbStr);
    }
    if (_sceMpegMbSlots.slot[arg0].intra != 0) {
        func_0028B3D8(_sceMpegMbSlots.slot[arg0].dst, _sceMpegMbSlots.slot[arg0].blockBuf);
    } else if (_sceMpegMbSlots.slot[arg0].skipped != 0) {
        func_0028B3D8(_sceMpegMbSlots.slot[arg0].dst, _sceMpegSprPred);
    } else {
        _addBlock(_sceMpegMbSlots.slot[arg0].dst, _sceMpegSprPred, _sceMpegMbSlots.slot[arg0].blockBuf);
    }
}
