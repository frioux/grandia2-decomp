#include "fs.h"
/* G: 8 */

extern FsHandle D_003F2BD0[];
extern u8 D_003F2B80[0x20]; /* the client used to copy from the IOP */
extern s8 D_004017B8; /* a copy is in flight */

extern s32 iopCommand(s16 command, s32 a, s32 b, s32 c);
extern void iopUpdate(void);
extern void iopDelay(void);
extern s32 fsAvailable(s32 handle, void *info);
extern s32 fsTransfer(s32 handle, u8 *destination, s32 sectors);
extern s32 fsClose(s32 handle);
extern s32 sceSifCheckStatRpc(void *client);
extern s32 sceSifGetOtherData(void *receive, void *source, void *destination, s32 size, s32 mode);

s32 fsTransferDone(void) {
    if (D_004017B8 != 0 && sceSifCheckStatRpc(D_003F2B80) != 0) {
        return 0;
    }
    return 1;
}

s32 fsFetch(u8 *source, u8 *destination, s32 size) {
    s32 result;

    if (size <= 0) {
        return -0xD;
    }
    result = sceSifGetOtherData(D_003F2B80, source, destination, size, 1);
    if (result == 0) {
        D_004017B8 = 1;
    } else {
        D_004017B8 = 0;
    }
    return result;
}
