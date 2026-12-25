#include "common.h"
/* G: 8 */

/* a file on the disc: open handles keep where it is and how far we are */
typedef struct {
    s16 busy;
    s16 unk2;
    u32 lba;
    s32 size;
    s32 position; /* sectors */
} FsHandle; /* size 0x10 */

/* what the IOP reports about each handle's read buffer */
typedef struct {
    s16 state;    /* 2 and up: cannot take another read */
    s16 ready;    /* sectors waiting */
    s16 readAt;   /* sector of the ring they start at */
    s16 writeAt;
    s16 capacity; /* sectors */
    u8 padA[6];
    u8 *buffer; /* in IOP memory */
    u8 pad14[0xC];
} IopFile; /* size 0x20 */

typedef struct {
    u8 pad0[0xC];
    s16 acknowledged;
    s16 count; /* the last command sequence number the status covers */
    u32 discState;
    u8 pad14[8];
    s16 discError;
    u8 pad1E[2];
    u32 discType;
    u8 pad24[4];
    u32 unk28;
    u8 pad2C[0x54];
    IopFile files[4];
} IopStatus;

extern IopStatus *D_004017A0;
extern s32 D_004017BC;
extern s32 D_004017F4;
extern void *D_00401800; /* current directory */
extern void *D_003F2BB0[7];
extern FsHandle D_003F2BD0[];
extern char D_003F2C40[];

typedef struct {
    u32 lba;
    s32 size;
} FsInfo;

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

s32 fsTell(u32 handle) {
    if (handle >= 4) {
        return -2;
    }
    if (D_003F2BD0[handle].busy != 0) {
        return D_003F2BD0[handle].position;
    }
    return -2;
}

s32 fsClose(u32 handle) {
    if (handle < 4 && D_003F2BD0[handle].busy != 0) {
        if (iopCommand(0x120, handle, 0, 0) == 0) {
            return -1;
        }
        D_003F2BD0[handle].size = 0;
        D_003F2BD0[handle].busy = 0;
        D_004017BC = -0x10;
        return fsAvailable(handle, 0);
    }
    return -2;
}

s32 fsSeek(u32 handle, s32 sector) {
    if (handle >= 4) {
        return -2;
    }
    if (D_003F2BD0[handle].busy != 0) {
        if (D_003F2BD0[handle].size < sector << 11) {
            return -4;
        }
        D_003F2BD0[handle].position = sector;
        return sector;
    }
    return -2;
}

/* asks the IOP to read the next sectors into its buffer */
s32 fsRead(u32 handle, s32 sectors) {
    if (handle >= 4) {
        return -2;
    }
    if (sectors <= 0) {
        return -4;
    }
    if (D_003F2BD0[handle].busy == 0) {
        return -2;
    }
    if (D_003F2BD0[handle].size + 0x800 < (D_003F2BD0[handle].position + sectors) << 11) {
        return -4;
    }
    if (D_004017A0->files[handle].state >= 2) {
        return -7;
    }
    if (iopCommand(0x101, handle, D_003F2BD0[handle].lba + D_003F2BD0[handle].position, sectors) == 0) {
        return -6;
    }
    D_003F2BD0[handle].position += sectors;
    return 0;
}
