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
