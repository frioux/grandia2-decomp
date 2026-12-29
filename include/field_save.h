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
    u8 pad344[0xE0];
    u8 vars[0x100];
    u8 flags524[0x20];
    u8 flags544[0x20];
    u8 flags564[0x10];
    u8 flags574[0xA0];
    u8 flags614[0x20];
    u8 flags634[8];
    u8 flags63C[0x10];
    u8 flags64C[0x10];
    f32 unk65C;
    s32 screenX, screenY; /* the picture's offset */
    u8 radarArea; /* the compass lists the places of this area */
    s8 radarGroup; /* and points at this one of them */
} SaveStatus;

extern SaveStatus *gSaveData;

/* where the status pages' edit cursor is */
typedef struct {
    s32 line;
    s32 column;
} DebugStatusCursor;

extern DebugStatusCursor gDebugCursor;

#endif
