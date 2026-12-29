/* The map's entry points (docs/map-loading.md). */
#ifndef FIELD_ENTRANCE_H
#define FIELD_ENTRANCE_H

#include "common.h"

typedef struct {
    u16 id;
    s16 flag;           /* bit 0 of the record's flags */
    f32 pos[3];
    f32 unk10;          /* from the record; no reader found */
    u16 unk14;
    u16 unk16;
    u16 unk18;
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
