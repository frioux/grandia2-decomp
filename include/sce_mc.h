/* Sony's libmc structures. */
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

#endif
