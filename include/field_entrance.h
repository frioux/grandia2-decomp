/* The map's entry points (docs/map-loading.md). */
#ifndef FIELD_ENTRANCE_H
#define FIELD_ENTRANCE_H

#include "common.h"

typedef struct {
    u16 id;
    u16 flags;          /* 1: camYaw is not used */
    f32 pos[3];
    f32 camYaw;         /* the camera's, in degrees */
    s16 enter;          /* 1 fades in over fadeFrames; -1 walks in, -3 further, -2 stands */
    s16 fadeFrames;
    s16 walkFrames;
    u8 unk1A[2];
    f32 walk[3];        /* the step of walking in */
    f32 angle;          /* the party's heading, in degrees */
} EntryPoint;

typedef struct {
    u32 count;
    EntryPoint *entries;
} EntryTable;

extern EntryTable *mapEntrances;

extern EntryPoint *MapEntranceGetCurrent(void);

void MapEntranceSetCount(s32 count);

#endif
