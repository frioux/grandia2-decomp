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

s32 func_00276060(void) {
    return 0;
}

s32 func_00276068(void) {
    return 0;
}
