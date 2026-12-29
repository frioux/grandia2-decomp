/*
 * The start of the save data, as the debug menu's status pages label it; the
 * item counts follow.
 */
#ifndef FIELD_SAVE_H
#define FIELD_SAVE_H

#include "common.h"

#define SAVE_ITEM_COUNT 800

typedef struct {
    s32 playFrames; /* 30 to the second */
    s32 gold;
    s32 skillPoints;
    s32 magicPoints;
    s32 encounters;
    s32 escapes;
    s32 defeats;
    s32 continues;
    u8 pad20[3];
    s8 ai;
    s8 itemCount[SAVE_ITEM_COUNT];
} SaveStatus;

extern SaveStatus *gSaveData;

/* where the status pages' edit cursor is */
typedef struct {
    s32 line;
    s32 column;
} DebugStatusCursor;

extern DebugStatusCursor gDebugCursor;

#endif
