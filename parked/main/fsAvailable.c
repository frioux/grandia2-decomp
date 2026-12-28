/* score 60: the two stores ahead of the buffer read are kept apart by the empty loop. */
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
extern s16 D_004017C0;

s32 fsAvailable(u32 handle, FsBuffer *info) {
    s32 ret;
    s32 d;
    if (handle >= 4) {
        return -2;
    }
    ret = D_004017A0->files[handle].ready;
    if (D_004017C0 != 0) {
        d = D_004017A0->count - D_004017C0;
        if (d < (-0x7FFF)) {
            d += 0x10000;
        }
        if (((u32) d) > 0x7FFF) {
            ret = 0;
        }
    }
    if (info != 0) {
        info->ready = ret;
        do {
        }
        while (0);
        info->unk4 = 0;
        info->buffer = D_004017A0->files[handle].buffer;
        info->writeAt = D_004017A0->files[handle].writeAt;
        info->capacity = D_004017A0->files[handle].capacity;
    }
    return ret;
}
