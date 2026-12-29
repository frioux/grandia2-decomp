/*
 * The main executable's disc file library: Sega's GD file system calls on top
 * of the PS2 driver in fs.h.  Layouts are what gdFsInit and its users show.
 */
#ifndef GDFS_WORK_H
#define GDFS_WORK_H

#include "common.h"

struct GdFsWork;

/* one open file, what gdFsOpen returns */
typedef struct GdFsFile {
    struct GdFsWork *owner;
    s32 handle; /* fsOpen's */
    u8 pad8[4];
    s32 size;    /* bytes */
    s32 sectors;
    s32 position;  /* gdFsSeek's, in sectors */
    s32 done;      /* sectors the last read has moved */
    s32 requested; /* and was asked for */
    u8 *buffer;    /* where gdFsReqRd32 is putting them */
    u8 pad24[0x28];
    s16 open;
    u8 pad4E[2];
    s16 state; /* GDFS_STAT_* */
    u8 pad52[2];
} GdFsFile; /* size 0x54 */

#define GDFS_STAT_IDLE 0
#define GDFS_STAT_DONE 1
#define GDFS_STAT_READING 2
#define GDFS_STAT_SYNC_READ 4 /* while gdFsRead runs */
#define GDFS_STAT_ERROR 5

/* gdFsGetDrvStat's answers */
#define GDD_DRVSTAT_BUSY 0
#define GDD_DRVSTAT_PAUSE 1
#define GDD_DRVSTAT_STANDBY 2
#define GDD_DRVSTAT_SEEK 4
#define GDD_DRVSTAT_OPEN 6 /* the tray */
#define GDD_DRVSTAT_ERROR 9

/* gdFsSeek's origins */
#define GDD_SEEK_SET 0
#define GDD_SEEK_CUR 1
#define GDD_SEEK_END 2

typedef struct {
    u8 unk0[0xA];
    char name[0x22];
} GdFsDirEntry; /* size 0x2C */

/* a directory, in the caller's memory; entries[0] is the directory itself and
 * its name is the path */
typedef struct {
    s32 used;     /* entries */
    s32 capacity;
    u8 pad8[8];
    GdFsDirEntry entries[1];
} GdFsDir; /* size 0x3C with the first */

typedef struct GdFsWork {
    s32 count; /* files[] */
    u8 pad4[0xC];
    GdFsDir *dir; /* the current directory */
    u8 pad14[8];
    GdFsFile *volatile current; /* the file last opened */
    u8 pad20[0x18];
    s16 unk38;
    u8 pad3A[0x1080 - 0x3A];
    GdFsFile files[1];
} GdFsWork;

extern GdFsWork *gdFsWork;
extern s32 gdFsReading;

#endif
