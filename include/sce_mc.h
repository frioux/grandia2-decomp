/* Sony's libmc: its structures and result codes.  (mc.h declares the calls as
 * the game makes them; the library's own files define them.) */
#ifndef SCE_MC_H
#define SCE_MC_H

#include "common.h"

typedef struct {
    s32 fd;
    s32 port;
    s32 slot;
    s32 size;
    s32 offset;
    s32 origin;
    void *buffer;
    void *param;
    u8 data[16];
} McParam;

typedef struct {
    s32 result;
    s32 mcservVersion;
    s32 mcmanVersion;
} McRecv;

typedef struct {
    s32 port;
    s32 slot;
    s32 flags;
    s32 maxent;
    void *table;
    char name[0x400];
} McName;

typedef struct SemaParam {
    s32 currentCount;
    s32 maxCount;
    s32 initCount;
    s32 numWaitThreads;
    u32 attr;
    u32 option;
} SemaParam;

/* what sceMcSync answers */
#define sceMcExecIdle (-1)
#define sceMcExecRun 0
#define sceMcExecFinish 1

/* the commands it names */
#define sceMcFuncNoCardInfo 1
#define sceMcFuncNoClose 3
#define sceMcFuncNoRead 5
#define sceMcFuncNoWrite 6
#define sceMcFuncNoFormat 16

/* their results; below -10 the card cannot be talked to */
#define sceMcResSucceed 0
#define sceMcResChangedCard (-1)
#define sceMcResNoFormat (-2)
#define sceMcResFullDevice (-3)
#define sceMcResNoEntry (-4)
#define sceMcResDeniedPermit (-5)
#define sceMcResFailReplace (-8)

#define sceMcTypeNoCard 0
#define sceMcTypePS2 2

/* sceMcOpen's modes */
#define SCE_RDONLY 0x0001
#define SCE_RDWR 0x0003
#define SCE_CREAT 0x0200

typedef struct {
    u8 reserved, sec, min, hour;
    u8 day, month;
    u16 year;
} sceMcStDateTime;

/* an entry of sceMcGetDir's table */
typedef struct {
    sceMcStDateTime create;
    sceMcStDateTime modify;
    u32 fileSizeByte;
    u16 attrFile;
    u16 reserved1;
    u32 reserved2;
    u32 pdaAplNo;
    u8 entryName[0x20];
} sceMcTblGetDir;

/* the icon.sys of a save directory */
typedef struct {
    char head[4]; /* "PS2D" */
    u16 reserved1;
    u16 offsLF; /* where the title breaks */
    u32 reserved2;
    u32 transRate;
    s32 bgColor[4][4];
    f32 lightDir[3][4];
    f32 lightColor[3][4];
    f32 ambient[4];
    char titleName[0x44];
    char fnameView[0x40];
    char fnameCopy[0x40];
    char fnameDel[0x40];
    u8 reserved3[0x200];
} sceMcIconSys; /* 0x3C4 bytes */

#endif
