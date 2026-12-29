#include "fs.h"
/* G: 8 */

extern FsHandle sndStrmSlots[];
extern u8 sndIopRecvData[0x20]; /* the client used to copy from the IOP */
extern s8 sndIopRecvBusy; /* a copy is in flight */

extern s32 iopCommand(s16 command, s32 a, s32 b, s32 c);
extern void iopUpdate(void);
extern void iopDelay(void);
extern s32 fsAvailable(s32 handle, void *info);
extern s32 fsTransfer(s32 handle, u8 *destination, s32 sectors);
extern s32 fsClose(s32 handle);
extern s32 sceSifCheckStatRpc(void *client);
extern s32 sceSifGetOtherData(void *receive, void *source, void *destination, s32 size, s32 mode);

s32 fsTransferDone(void) {
    if (sndIopRecvBusy != 0 && sceSifCheckStatRpc(sndIopRecvData) != 0) {
        return 0;
    }
    return 1;
}

s32 fsFetch(u8 *source, u8 *destination, s32 size) {
    s32 result;

    if (size <= 0) {
        return -0xD;
    }
    result = sceSifGetOtherData(sndIopRecvData, source, destination, size, 1);
    if (result == 0) {
        sndIopRecvBusy = 1;
    } else {
        sndIopRecvBusy = 0;
    }
    return result;
}

u32 gsFloatToFixed4(f32 v) {
    s32 whole;
    u16 low;
    s32 hi;

    whole = (low = v);
    v -= low;
    v *= 15.0f;
    hi = (whole = (u16)((u16)whole << 4));
    if (v >= 0.0f) {
        return hi | (u16)(s32)(v + 0.5f);
    }
    return (u16)(hi | (s32)(v - 0.5f));
}
