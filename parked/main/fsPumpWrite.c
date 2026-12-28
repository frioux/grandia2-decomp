/* score 120: it may carry search constructs. */
#include "common.h"
/* G: 8 */

typedef struct  {
    s16 sequence;
    s16 command;
    s32 a;
    s32 b;
    s32 c;
} IopCommand;
typedef struct  {
    s16 busy;
    s16 unk2;
    u32 lba;
    s32 size;
    s32 position;
} FsHandle;
typedef struct  {
    s16 state;
    s16 ready;
    s16 readAt;
    s16 writeAt;
    s16 capacity;
    u8 padA[6];
    u8 *buffer;
    u8 pad14[0xC];
} IopFile;
typedef struct  {
    u8 pad0[0xC];
    s16 acknowledged;
    s16 count;
    u32 discState;
    u8 pad14[8];
    s16 discError;
    u8 pad1E[2];
    u32 discType;
    u8 pad24[4];
    u32 unk28;
    u8 pad2C[0x14];
    struct  {
        u8 state;
        u8 pad1[7];
    } sound[8];
    IopFile files[4];
} IopStatus;
typedef struct  {
    u32 type;
    u32 state;
    s32 error;
    s32 zero;
    u32 unk;
} DiscStatus;
typedef struct FsEntry {
    char name[0xE];
    s16 type;
    s32 lba;
    s32 size;
    struct FsEntry *children;
    u32 unk1C;
} FsEntry;
typedef struct  {
    u32 lba;
    s32 size;
} FsInfo;
typedef struct  {
    s32 ready;
    s32 unk4;
    u8 *buffer;
    s32 writeAt;
    s32 capacity;
} FsBuffer;
typedef struct  {
    u32 source;
    u32 destination;
    s32 size;
    s32 mode;
} SifDmaTransfer;
extern IopStatus *D_004017A0;
extern s16 D_00401784;
extern s16 D_004017C2;
extern s16 D_004017C4;
extern s32 D_004017C8;
extern s32 D_004017CC;
extern s32 D_004017D0;
extern u8 *D_004017E0;
extern SifDmaTransfer D_003F2BA0;
extern s32 iopCommand(s16 command, s32 a, s32 b, s32 c);
extern s32 SifSetDma(SifDmaTransfer *transfer, s32 count);
extern s32 SifDmaStat(s32 id);

s32 fsPumpWrite(void) {
    if (D_004017D0 > 0) {
        if (D_004017C4 != 0) {
            if (SifDmaStat(D_004017C4) < 0) {
                if (iopCommand(0x160, D_004017C8, D_004017CC, 0) <= 0) {
                    return -3;
                }
                D_003F2BA0.source = (u32) D_004017E0;
                D_004017C2 = D_00401784;
                D_003F2BA0.destination = (s16) D_004017A0->files[D_004017C8].buffer;
                D_003F2BA0.size = D_004017D0 << 11;
                D_003F2BA0.mode = 0;
                D_004017C4 = SifSetDma(&D_003F2BA0, 1);
                if (D_004017C4 == 0) {
                    return -2;
                }
                D_004017D0 = 0;
                D_004017CC = 0;
            }
        }
    } else {
        if (D_004017C4 == 0) {
            return 0;
        }
        if (SifDmaStat(D_004017C4) >= 0) {
            return 1;
        }
        if (iopCommand(0x160, D_004017C8, D_004017CC, 0) <= 0) {
            return -4;
        }
        D_004017C4 = 0;
        D_004017C2 = D_00401784;
        return 0;
    }
    return 1;
}
