/* The map's entry points (docs/map-loading.md). */
#ifndef FIELD_ENTRANCE_H
#define FIELD_ENTRANCE_H

#include "common.h"

typedef struct {
    u16 id;
    u8 pad2[0x2A];
} EntryPoint;

typedef struct {
    u32 count;
    EntryPoint *entries;
} EntryTable;

extern EntryTable *mapEntrances;

void MapEntranceSetCount(s32 count);

#endif
