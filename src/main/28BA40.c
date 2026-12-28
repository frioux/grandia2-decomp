/* Sony PS2 SDK library code (libmpeg; its decoder follows MSSG mpeg2decode): see THIRD_PARTY.md. */
#include "common.h"

typedef struct {
    s32 unk0[8];
} Info;

extern void _sceMpegErrorf(s32 *, s32);
extern void _sceMpegError(s32 *);
extern s32 _getMacroblockAddressIncrement();
extern s32 _showBits(s32);
extern void _flushBuffer(s32);
extern void _nextStartCode();
extern s32 func_0028CE08();
extern s32 Fault_Flag;
extern s32 mb_width;
extern s32 _sceMpegDcReset;

s32 _sliceA0(s32 arg0, s32 *arg1, s32 *arg2, Info *info) {
    s32 temp_s2;
    s32 temp_v0;
    s32 temp_v0_2;
    Fault_Flag = 0;
    _nextStartCode();
    temp_v0 = _showBits(0x20);
    if (((u32) (temp_v0 - 0x101)) >= 0xAFU) {
        _sceMpegErrorf(STR_00400078, temp_v0);
        return 2;
    }
    _flushBuffer(0x20);
    temp_s2 = func_0028CE08();
    temp_v0_2 = _getMacroblockAddressIncrement();
    *arg2 = temp_v0_2;
    if (Fault_Flag != 0) {
        _sceMpegError(STR_004000A0);
        return 1;
    }
    *arg1 = (((((temp_s2 << 7) + (temp_v0 & 0xFF)) - 1) * mb_width) + temp_v0_2) - 1;
    *arg2 = 1;
    _sceMpegDcReset = 1;
    info->unk0[5] = 0;
    info->unk0[4] = 0;
    info->unk0[1] = 0;
    info->unk0[0] = 0;
    info->unk0[7] = 0;
    info->unk0[6] = 0;
    info->unk0[3] = 0;
    info->unk0[2] = 0;
    return 0;
}
