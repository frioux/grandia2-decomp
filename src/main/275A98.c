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

s32 fsStartTransfer(u32 handle, u8 *destination, s32 sectors) {
    IopStatus *iop;
    u8 *source;
    s32 elapsed;
    s32 count;
    s32 bytes;

    if (handle >= 4 || D_004017BC >= 0) {
        return -2;
    }
    if (fsTransferDone() == 0) {
        return -0xF;
    }
    iop = D_004017A0;
    if (D_004017C0 != 0) {
        elapsed = iop->count - D_004017C0;
        if (elapsed < -0x7FFF) {
            elapsed += 0x10000;
        }
        if ((u32)elapsed > 0x7FFF) {
            return -0xA;
        }
    }
    if (iop->files[handle].ready < sectors) {
        return -0xD;
    }
    if (sectors <= 0) {
        return -4;
    }
    source = iop->files[handle].buffer + (iop->files[handle].readAt << 11);
    count = iop->files[handle].capacity - iop->files[handle].readAt;
    if (count < sectors) {
        bytes = count << 11;
        D_004017B9 = 1;
        D_004017E8 = sectors - count;
        D_004017DC = destination + bytes;
        D_004017E4 = count;
    } else {
        count = sectors;
        D_004017B9 = 0;
        D_004017E4 = count;
        bytes = count << 11;
        D_004017E8 = 0;
        D_004017DC = 0;
    }
    if (fsFetch(source, destination, bytes) != 0) {
        return -0x100;
    }
    D_004017BC = handle;
    return 0;
}
