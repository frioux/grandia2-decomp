/*
 * The save data: the totals the debug menu's status pages label, the item
 * counts, and a few settings further on.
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
    u16 options; /* a bit for each of the options page's choices */
    u8 pad22;
    s8 ai; /* the tactic when the whole party is set at once */
    s8 itemCount[SAVE_ITEM_COUNT];
    u8 pad344[0x660 - 0x344];
    s32 screenX, screenY; /* the picture's offset */
    u8 pad668;
    s8 radarGroup;
} SaveStatus;

extern SaveStatus *gSaveData;

/* where the status pages' edit cursor is */
typedef struct {
    s32 line;
    s32 column;
} DebugStatusCursor;

extern DebugStatusCursor gDebugCursor;

#endif
