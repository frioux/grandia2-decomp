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
    s16 flag;           /* bit 0 of the record's flags */
    f32 pos[3];
    f32 unk10;          /* from the record; never read */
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

void MapEntranceSetCount(s32 count);

#endif
