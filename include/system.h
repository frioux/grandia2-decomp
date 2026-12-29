/*
 * The main executable's own system functions that several of its modules
 * call: disc files (src/main/sys_file.c over gdfs.c) and the heap.
 */
#ifndef SYSTEM_H
#define SYSTEM_H

#include "gdfs_work.h"

/* gdfs.c */
extern s32 gdFsChangeDir(const char *path);
extern GdFsFile *gdFsOpen(const char *name, GdFsDir *dir);
extern s32 gdFsRead(GdFsFile *file, s32 sectors, void *destination);
extern void gdFsClose(GdFsFile *file);
extern s32 gdFsGetFileSize(GdFsFile *file, s32 *size);
extern s32 gdFsGetFileSctSize(GdFsFile *file, s32 *sectors);
extern s32 gdFsGetStat(GdFsFile *file);
extern s32 gdFsSeek(GdFsFile *file, s32 sectors, s32 origin);
extern s32 gdFsStop(GdFsFile *file);
extern s32 gdFsReqDrvRead(GdFsFile *file, s32 sectors);
extern s32 gdFsReqRd32(GdFsFile *file, s32 sectors, void *buffer);
extern char *gdFsGetCurrentDir(void);

/* sys_file.c: the same, retried until they succeed */
extern void sysChangeDir(const char *directory);
extern GdFsFile *sysFileOpen(const char *name, GdFsDir *dir);
extern void sysFileRead(GdFsFile *file, s32 sectors, void *destination);

extern void *memAlloc(s32 size);
extern void memFree(void *memory);

#endif
