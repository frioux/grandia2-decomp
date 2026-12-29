/*
 * The archive reader (src/main/afs.c): numbered partitions, each an archive
 * whose table of contents is read once, and up to 16 files open in them.
 */
#ifndef AFS_H
#define AFS_H

#include "system.h"

#define AFS_PARTITIONS 0x110 /* 0x100 to load archives into, then 16 for files opened by name */
#define AFS_STREAMS 16

/* the start of an archive */
typedef struct {
    s32 offset;
    s32 size;
} AfsEntry;

typedef struct {
    s32 magic;
    s32 count;
    AfsEntry entries[1];
} AfsToc;

typedef struct {
    s32 unk0;
    s32 tocSize; /* bytes */
    s32 unk8;
    s32 count;
    u8 unk10[8];
    char name[0x20];
    GdFsFile *file;
    GdFsDir dir; /* where the archive is */
    AfsToc *toc;
} AfsPartition; /* size 0x7C */

/* a partition from here on holds one file opened by name */
#define AFS_FILE_PARTITIONS 0x100

/* AfsStream.state, and what afsGetState answers */
#define AFS_STATE_CLOSED 0 /* in the stream: open and nothing under way */
#define AFS_STATE_IDLE 1
#define AFS_STATE_READING 2
#define AFS_STATE_DONE 3 /* only answered */
#define AFS_STATE_FAILED 4

/* what afsOpen returns */
typedef struct {
    s8 used;
    s8 state; /* AFS_STATE_* */
    u8 pad2[0xA];
    s32 partition;
    s32 sectors;
    s32 size;
    s32 position;
    u8 pad1C[0xC];
    GdFsFile *file; /* set for a file opened by name */
    u8 pad2C[4];
} AfsStream; /* size 0x30 */

extern AfsPartition gAfsPartitions[AFS_PARTITIONS];
extern void afsReset(void);
extern AfsStream gAfsHandles[AFS_STREAMS];

#endif
