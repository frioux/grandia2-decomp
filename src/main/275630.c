#include "fs.h"
/* G: 8 */

extern IopStatus *D_004017A0;
extern s32 D_004017BC;
extern s32 D_004017F4;
extern void *D_00401800; /* current directory */
extern void *D_003F2BB0[7];
extern FsHandle D_003F2BD0[];
extern char D_003F2C40[];

extern s32 fsFind(char *path, FsInfo *info);
extern s32 fsAvailable(s32 handle, void *info);
extern s32 iopCommand(s16 command, s32 a, s32 b, s32 c);
extern s32 fsStartTransfer(u32 handle, u8 *destination, s32 sectors);
extern s32 fsPumpTransfer(u32 handle);
extern s32 fsTransferDone(void);
extern s32 fsFetch(u8 *source, u8 *destination, s32 size);
extern u8 D_004017B9;
extern s16 D_004017C0;
extern u8 *D_004017DC;
extern s32 D_004017E4;
extern s32 D_004017E8;

s32 func_00275630(void) {
    return 0;
}

static inline void spin(s32 loops) {
    while (loops-- > 0) {
    }
}

s32 fsPushDirectory(void) {
    if (D_004017F4 < 7) {
        D_003F2BB0[D_004017F4] = D_00401800;
        D_004017F4++;
        return 0;
    }
    return -5;
}

s32 fsPopDirectory(void) {
    if (D_004017F4 <= 0) {
        return -5;
    }
    D_004017F4--;
    D_00401800 = D_003F2BB0[D_004017F4];
    return 0;
}

s32 fsOpen(char *path) {
    FsInfo info;
    s32 handle;
    s32 i;

    i = fsFind(path, &info);
    if (i < 0) {
        return i;
    }
    if (*path == '#') {
        path++;
        if (D_003F2BD0[3].busy != 0) {
            return -2;
        }
        handle = 3;
    } else {
        for (handle = 0; handle < 4; handle++) {
            if (D_003F2BD0[handle].busy == 0) {
                break;
            }
        }
    }
    if (handle < 4) {
        D_003F2BD0[handle].busy = 1;
        D_003F2BD0[handle].unk2 = 0;
        D_003F2BD0[handle].lba = info.lba;
        D_003F2BD0[handle].size = info.size;
        for (i = 0; path[i] != 0; i++) {
            D_003F2C40[i] = path[i];
        }
        D_003F2C40[i] = 0;
        D_003F2BD0[handle].position = 0;
    } else {
        handle = -2;
    }
    return handle;
}
