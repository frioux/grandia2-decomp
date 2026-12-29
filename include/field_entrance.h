/* The map's entry points (docs/map-loading.md). */
#ifndef FIELD_ENTRANCE_H
#define FIELD_ENTRANCE_H

#include "common.h"

/* with these the screen fades in and the leader walks in for a set time, or not at all */
#define ENTRY_ARRIVE_WALK -1        /* 20 frames */
#define ENTRY_ARRIVE_STAND -2
#define ENTRY_ARRIVE_WALK_LONG -3   /* 40 frames */

typedef struct {
    u16 id;
    u16 flags;          /* 1: camYaw is not used */
    f32 pos[3];
    f32 camYaw;         /* the camera's, in degrees */
    s16 arrival;        /* ENTRY_ARRIVE_*, or 0 and up: see FieldPlaceAtEntry */
    s16 fadeFrames;     /* of the fade in, with arrival 1 */
    s16 walkFrames;     /* how long the leader walks on, with arrival 0 and up */
    u8 pad1A[2];
    f32 dir[3];         /* a step the way the angle faces */
    f32 angle;          /* degrees */
} EntryPoint;

typedef struct {
    u32 count;
    EntryPoint *entries;
} EntryTable;

extern EntryTable *mapEntrances;

extern EntryPoint *MapEntranceGetCurrent(void);

void MapEntranceSetCount(s32 count);

#endif
