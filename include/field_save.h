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
    u8 talking;          /* bit 0: the leader is talking to someone */
    s8 ai; /* the tactic when the whole party is set at once */
    s8 itemCount[SAVE_ITEM_COUNT];
    u8 pad344[0xE0];
    /* the script's variables, 0x238 bytes in all. Script flags (EvtScnrFlagGet)
     * are numbered from the first of them, so systemFlags are 0x800 and up. */
    u8 vars[0x100];
    u8 systemFlags[0x20]; /* the first is the party, a bit for each character */
    u8 mapVars32[0x20];   /* cleared with each new map, as are the next */
    u8 mapVars16[0x10];
    u8 saveFlags[0xA0];   /* SaveFlagTest's */
    u8 varArea32[0x20];
    u8 varArea8[8];
    u8 varArea63C[0x10];
    u8 varArea64C[0x10];
    f32 gauge;            /* a battle's, handed on to the next */
    s32 screenX, screenY; /* the picture's offset */
    u8 compassZone;       /* which of the map's places the compass shows */
    s8 radarGroup;
    u8 unk66A[0xE];       /* the block copied whole is 0x678 bytes */
} SaveStatus;

extern SaveStatus *gSaveData;

/* where the status pages' edit cursor is */
typedef struct {
    s32 line;
    s32 column;
} DebugStatusCursor;

extern DebugStatusCursor gDebugCursor;

#endif
