/*
 * The main executable's own system functions that several of its modules
 * call: disc files (src/main/sys_file.c over gdfs.c), the heap, and what the
 * boot and main loop modules share.  (The overlays reach some of the variables
 * through sys_vars.h instead.)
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
extern s32 gdFsGetDrvStat(void);
extern s32 gdFsInit(s32 count, GdFsWork *work, s32 entries, GdFsDir *dir);
extern void gdFsFinish(void);

/* sys_file.c: the same, retried until they succeed */
extern void sysChangeDir(const char *directory);
extern GdFsFile *sysFileOpen(const char *name, GdFsDir *dir);
extern void sysFileRead(GdFsFile *file, s32 sectors, void *destination);

extern void *memAlloc(s32 size);
extern void memFree(void *memory);

/* sys_system.c, and SYSTEM.INI's settings */
extern void sysSystemInit(s32 mode, s32 frame, s32 count);
extern void sysSystemExit(void);
extern void sysIniReadSettings(void);
extern s32 sysProgramNumber; /* the program the main loop loads next */
extern s32 sysDebugMode;
extern s32 sysDemoMode;
extern s32 sysVmsWarningEnabled;

/* pad.c: the memory card screens */
extern void padRepeatInit(void);
extern void vmsLcdUpdate(u8 *images);
extern s32 sysCheckVmsWarning(void);
extern s32 vmsLcdFrame;
extern s32 vmsLcdLastFrame;
extern u8 vmsLcdShown[8]; /* each screen: has been written to */

/* boot_card_check.c, sys_warning.c */
extern void checkSaveArea(void);
extern s32 sysWarningScreen(s32 mode);

/* the C library and the machine layer, as the boot code calls them */
extern s32 printf(const char *format, ...);
extern s32 sprintf(char *buffer, const char *format, ...);
extern void *memset(void *memory, s32 value, u32 size);
extern void *memcpy(void *destination, const void *source, u32 size);
extern char *strcpy(char *destination, const char *source);
extern u32 syCblCheckCable(void);
extern void syBtExit(void);

#endif
