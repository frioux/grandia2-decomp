#ifndef FS_H
#define FS_H

#include "common.h"
#include "sce_sif.h"

/* The disc file layer and its link to the sound driver on the IOP, which does
   the reading: a queue of commands sent by DMA, and a status block fetched
   back the other way. */

typedef struct {
    s16 sequence;
    s16 command;
    s32 a;
    s32 b;
    s32 c;
} IopCommand; /* size 0x10 */

/* a file on the disc: open handles keep where it is and how far we are */
typedef struct {
    s16 busy;
    s16 unk2;
    u32 lba;
    s32 size;
    s32 position; /* sectors */
} FsHandle; /* size 0x10 */

/* what the IOP reports about each handle's or stream's read buffer */
typedef struct {
    s16 state;    /* 2 and up: cannot take another read */
    s16 ready;    /* sectors waiting */
    s16 readAt;   /* sector of the ring they start at */
    s16 writeAt;
    s16 capacity; /* sectors */
    u16 unkA;
    s32 readLength;
    s32 buffer;   /* in IOP memory */
    s32 requested;
    s32 lba;
    s32 unk1C;
} IopFile; /* size 0x20 */

typedef struct {
    u8 state;
    u8 pad1[3];
    s32 length;
} IopSoundSlot; /* size 8 */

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
    s32 movieState;
    s8 bankState[16];
    IopSoundSlot sound[8]; /* the sound driver's streams and banks */
    IopFile files[4];
} IopStatus;

typedef struct {
    u32 type;
    u32 state;
    s32 error;
    s32 zero;
    u32 unk;
} DiscStatus;

/* one name of the directory tree read from the disc */
typedef struct FsEntry {
    char name[0xE];
    s16 type; /* ISO 9660 file flags: 2 is a directory */
    s32 lba;
    s32 size;
    struct FsEntry *children;
    u32 unk1C;
} FsEntry; /* size 0x20 */

typedef struct {
    u32 lba;
    s32 size;
} FsInfo;

/* what fsAvailable says about a handle's read buffer */
typedef struct {
    s32 ready; /* sectors */
    s32 unk4;
    s32 buffer;
    s32 writeAt;
    s32 capacity;
} FsBuffer;

#endif
