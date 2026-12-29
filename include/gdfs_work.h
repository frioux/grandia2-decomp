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
    s32 unk14;
    s32 done;      /* sectors the last read has moved */
    s32 requested; /* and was asked for */
    u8 pad20[0x2C];
    s16 open;
    u8 pad4E[2];
    s16 state;
    u8 pad52[2];
} GdFsFile; /* size 0x54 */

/* a directory read into the caller's memory */
typedef struct {
    s32 unk0;
    s32 count; /* entries it has room for */
    u8 pad8[8];
    u8 entries[0xA];
    char path[0x22];
} GdFsDir; /* size 0x3C */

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
