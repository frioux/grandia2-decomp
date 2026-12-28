#include "fs.h"
/* G: 8 */

extern IopStatus *sndIopStatus;
extern s32 sndStrmFetchSlot;
extern s32 sndFsDirStackDepth;
extern void *sndFsCurDir; /* current directory */
extern void *sndFsDirStack[7];
extern FsHandle sndStrmSlots[];
extern char sndStrmLastName[];

extern s32 fsFind(char *path, FsInfo *info);
extern s32 fsAvailable(s32 handle, void *info);
extern s32 iopCommand(s16 command, s32 a, s32 b, s32 c);
extern s32 fsStartTransfer(u32 handle, u8 *destination, s32 sectors);
extern s32 fsPumpTransfer(u32 handle);
extern s32 fsTransferDone(void);
extern s32 fsFetch(u8 *source, u8 *destination, s32 size);
extern u8 sndStrmFetchWrapped;
extern s16 sndIopWaitSeq;
extern u8 *sndStrmFetchDst2;
extern s32 sndStrmFetchCount;
extern s32 sndStrmFetchRemain;

s32 func_00275630(void) {
    return 0;
}

static inline void spin(s32 loops) {
    while (loops-- > 0) {
    }
}

s32 fsPushDirectory(void) {
    if (sndFsDirStackDepth < 7) {
        sndFsDirStack[sndFsDirStackDepth] = sndFsCurDir;
        sndFsDirStackDepth++;
        return 0;
    }
    return -5;
}

s32 fsPopDirectory(void) {
    if (sndFsDirStackDepth <= 0) {
        return -5;
    }
    sndFsDirStackDepth--;
    sndFsCurDir = sndFsDirStack[sndFsDirStackDepth];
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
        if (sndStrmSlots[3].busy != 0) {
            return -2;
        }
        handle = 3;
    } else {
        for (handle = 0; handle < 4; handle++) {
            if (sndStrmSlots[handle].busy == 0) {
                break;
            }
        }
    }
    if (handle < 4) {
        sndStrmSlots[handle].busy = 1;
        sndStrmSlots[handle].unk2 = 0;
        sndStrmSlots[handle].lba = info.lba;
        sndStrmSlots[handle].size = info.size;
        for (i = 0; path[i] != 0; i++) {
            sndStrmLastName[i] = path[i];
        }
        sndStrmLastName[i] = 0;
        sndStrmSlots[handle].position = 0;
    } else {
        handle = -2;
    }
    return handle;
}
