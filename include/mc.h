/*
 * The memory card layer (src/main/mc_*.c): the Dreamcast backup unit calls
 * over Sony's libmc.  An operation that takes several frames is a state
 * (mcScreenState) with steps (mcScreenStep), run by mcStat.
 */
#ifndef MC_H
#define MC_H

#include "card.h"
#include "sce_mc.h"
#include "system.h"

/* results */
#define MC_ERR_NO_CARD (-0xFF)
#define MC_ERR_UNFORMATTED (-0xFD)
#define MC_ERR_CARD_FULL (-0xFC)
#define MC_ERR_FAILED (-0xFB)
#define MC_ERR_NO_FILE (-0xF9)
#define MC_ERR_SAVE (-0xF8)
#define MC_ERR_DENIED (-0xF5)
#define MC_ERR_REPLACE (-0xC0)
#define MC_ERR_READ_SPACE (-0xBF) /* card.h's CARD_ERR_OTHER_GAME */

/* what the completion and progress callbacks are told about */
#define MC_DONE_MOUNT 1
#define MC_DONE_REMOVED 2
#define MC_DONE_FORMAT 3
#define MC_DONE_READ 0xB
#define MC_DONE_SAVE 0xC
#define MC_DONE_DETECT 0x12 /* sent with MC_DETECT before every mount's */
#define MC_DETECT 0x41

/* McSaveWork's mcScreenState while a save runs */
enum {
    MC_SAVE_IDLE,
    MC_SAVE_MAKE_DIR,
    MC_SAVE_CHECK_ICONSYS,
    MC_SAVE_WRITE_ICONSYS,
    MC_SAVE_CHECK_ICON,
    MC_SAVE_LOAD_ICON,
    MC_SAVE_WRITE_ICON,
    MC_SAVE_SKIP, /* the icon is already there */
    MC_SAVE_UNUSED,
    MC_SAVE_WRITE_DATA,
    MC_SAVE_GET_INFO,
    MC_SAVE_FINISH
};

/* a file's size and date, as the Dreamcast's backup library reports them */
typedef struct {
    u32 fileSize;
    u16 blocks;
    u8 type;
    u8 copyFlag;
    u16 headerOffset;
    u16 year;
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
    u8 dayOfWeek;
} McFileInfo;

/* the header of a save as the caller gives it: the Dreamcast's backup file
 * header, of which this port only reads the data */
typedef struct {
    s32 words[22]; /* the comments, game name and icon fields */
    void *data;
    u32 size;
} McSaveHeader;

/* what is known of each of the two ports */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 recheck;
    s32 type; /* sceMcGetInfo's: 2 is a PS2 card */
    s32 free;
    s32 formatted;
    s32 lastType;
    s32 unk1C;
} McPortStatus; /* size 0x20 */

/* the save in progress */
typedef struct {
    s32 port;
    char path[0x20]; /* the directory, "/name" */
    char name[0x20];
    void *data;
    u32 size; /* bytes */
    CardDate stamp; /* when it was saved */
    s32 unk54;
    s32 fd;
    GdFsFile *file; /* the icon being read from disc */
    s32 result;
} McSaveWork;

typedef s32 (*McCallback)(s32 drive, s32 what, s32 value, s32 size);

extern McPortStatus mcPortStatus[2];
extern sceMcTblGetDir mcDirEntry;
extern McSaveWork mcWork;
extern s32 mcScreenState;
extern s32 mcScreenStep;
extern s32 mcCurrentDrive;
extern s32 mcPollPort;
extern s32 mcReadFd;
extern s32 mcReadSize;
extern s32 mcSaveProgress;
extern McCallback mcCompleteCallback;
extern McCallback mcProgressCallback;

/* mc_file.c */
extern void mcSyncWait(void);
extern s32 mcPortOfDrive(s32 drive);
extern s32 mcCheckSync(void);
extern s32 mcGetDiskInfo(s32 drive, CardDiskInfo *info);
extern s32 mcInit(s32 a, s32 b, s32 c, void (*idle)(void));
extern s32 mcFindFile(s32 drive, const char *name);
extern s32 mcGetFileInfo(s32 drive, const char *name, McFileInfo *info);

/* mc_status.c */
extern void mcSetCompleteCallback(McCallback callback);
extern void mcSetProgressCallback(McCallback callback);
extern s32 mcStat(s32 drive);
extern s32 mcOnSyncResult(s32 drive, s32 status, s32 command, s32 result);
extern s32 mcNotifyComplete(s32 drive, s32 what, s32 result, s32 size);
extern s32 mcNotifyProgress(s32 drive, s32 what, s32 done, s32 size);
extern s32 mcSaveStep(void);

extern s32 sceMcSync(s32 mode, s32 *command, s32 *result);
extern s32 sceMcGetInfo(s32 port, s32 slot, s32 *type, s32 *free, s32 *formatted);
extern s32 sceMcGetDir(s32 port, s32 slot, const char *name, u32 mode, s32 count, void *table);
extern s32 sceMcChdir(s32 port, s32 slot, const char *name, char *previous);
extern s32 sceMcMkdir(s32 port, s32 slot, const char *name);
extern s32 sceMcOpen(s32 port, s32 slot, const char *name, s32 mode);
extern s32 sceMcRead(s32 fd, void *buffer, s32 size);
extern s32 sceMcWrite(s32 fd, const void *buffer, s32 size);
extern s32 sceMcClose(s32 fd);
extern s32 sceMcFormat(s32 port, s32 slot);
extern s32 sceMcInit(void);

#endif
