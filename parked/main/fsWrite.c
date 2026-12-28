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
extern s16 D_004017C2;
extern s16 D_004017C4;
extern s32 D_004017C8;
extern s32 D_004017CC;
extern s32 D_004017D0;
extern s32 D_004017D4;
extern u8 *D_004017E0;
extern SifDmaTransfer D_003F2BA0;
extern s32 SifSetDma(SifDmaTransfer *transfer, s32 count);
extern s32 fsPumpWrite(void);

s32 fsWrite(s32 handle, u8 *source, s32 sectors) {
    s32 d;
    s16 at;
    s16 cap;
    s32 n;
    s16 temp_new;
    d = D_004017A0->count - D_004017C2;
    if (d < (-0x7FFF)) {
        d += 0x10000;
    }
    if (d < 0) {
        return -0xA;
    }
    if (fsPumpWrite() != 0) {
        return -1;
    }
    if (D_004017C2 == 0) {
        return -0xB;
    }
    at = D_004017A0->files[handle].writeAt;
    if (D_004017D4 == at) {
        return -0xC;
    }
    cap = D_004017A0->files[handle].capacity;
    D_004017C2 = 0;
    n = D_004017A0->files[handle].ready + sectors;
    if (cap < n) {
        return -3;
    }
    n = cap - at;
    D_003F2BA0.source = (u32) source;
    D_004017D4 = at;
    D_004017D0 = 0;
    temp_new = D_004017A0->files[handle].buffer;
    D_003F2BA0.destination = (u32) (temp_new + (at << 11));
    if (n < sectors) {
        sectors -= n;
        D_004017E0 = source + (n << 11);
        D_004017D0 = sectors;
    }
    D_003F2BA0.size = sectors << 11;
    D_003F2BA0.mode = 0;
    D_004017C4 = SifSetDma(&D_003F2BA0, 1);
    if (D_004017C4 == 0) {
        return -2;
    }
    D_004017C8 = handle;
    D_004017CC = sectors;
    return sectors;
}
