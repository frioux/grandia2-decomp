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
extern SceMpegMbSlots _sceMpegMbSlots;
extern s32 Fault_Flag;
s32 _getMacroblockAddressIncrement(void);
s32 _motionCompensation(s32, s32, s32, s32, s32 *, s32 *, s32 *);
s32 _sceMpegCheckBdec(void);
void _sceMpegError(s32);
void _sceMpegFinishMacroblock(s32);
u32 _showBits(s32);
s32 _slice(s32, s32);
s32 _sliceA0(s32, s32 *, s32 *, s32 *);
s32 _skippedMacroblock(void *, s32 *, void *, s32 *);
s32 _decodeMacroblock(s32 *, s32 *, s32 *, void *, void *, void *);
extern char _sceMpegTooManyMbStr[];
s32 _slice(s32 unused, s32 n) {
    u8 buf[0x20];
    u8 b20[0x10];
    u8 b30[0x10];
    s32 i;
    s32 cnt;
    s32 a;
    s32 b;
    s32 c;
    s32 ret;

    i = 0;
    cnt = 0;
    ret = _sliceA0(n, &i, &cnt, buf);
    if (ret != 0) {
        return ret;
    }
    Fault_Flag = 0;
    for (;;) {
        if (i >= n) {
            return 0;
        }
        _sceMpegMbSlots.slot[_sceMpegMbSlots.cur].skipped = 0;
        if (_sceMpegCheckBdec() == 0) {
            return 2;
        }
        if (cnt == 0) {
            if (_showBits(0x17) == 0 || Fault_Flag != 0) {
                Fault_Flag = 0;
                return 3;
            }
            cnt = _getMacroblockAddressIncrement();
            if (Fault_Flag != 0) {
                Fault_Flag = 0;
                return 1;
            }
        }
        if (i >= n) {
            _sceMpegError(_sceMpegTooManyMbStr);
            return 2;
        }
        if (cnt == 1) {
            if (_decodeMacroblock(&a, &b, &c, buf, b20, b30) == 0) {
                Fault_Flag = 0;
                return 1;
            }
        } else {
            if (_skippedMacroblock(buf, &b, b20, &a) == 0) {
                goto fail;
            }
        }
        if (_motionCompensation(i, cnt, a, b, buf, b20, b30) == 0) {
        fail:
            Fault_Flag = 0;
            return 2;
        }
        if (i != 0) {
            _sceMpegFinishMacroblock(_sceMpegMbSlots.cur ^ 1);
        }
        i++;
        cnt--;
        _sceMpegMbSlots.cur ^= 1;
    }
}
