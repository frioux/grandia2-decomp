/* The title program's memory card screen. */
#ifndef CARD_H
#define CARD_H

#include "common.h"

#define CARD_PORTS 2
#define CARD_SAVES 10       /* the save files looked for */
#define CARD_DEBUG_SAVES 23 /* and with the debug switch */

/* what the screen keeps of each port; the card library fills it */
typedef struct {
    s16 connected;
    u16 formatted;
    u32 result;      /* the last operation's */
    s32 progress;    /* the running operation's, out of */
    s32 progressMax;
    s32 operation;
    u8 diskInfo[0x38]; /* what mcGetDiskInfo fills in */
    s32 ready;         /* mounted */
    s32 workArea;      /* the mount's */
    u32 workSize;
    s32 fileCount;
} CardPort; /* 0x5C bytes */

/* gCardState */
enum {
    CARD_IDLE,
    CARD_CONNECTED,
    CARD_FORMATTING,
    CARD_LOADING,
    CARD_DELETING,
    CARD_MOUNTING,
    CARD_DONE
};

/* what the list shows of one save file */
typedef struct {
    s32 state; /* 0: a save; otherwise the library's error */
    s32 unk4;
    s32 playFrames; /* 30 to the second */
    char name[0x20];
    u8 members; /* a bit for each character in the party, from the top */
    u8 levels[8];
    u8 away;
    u8 pad36[6];
} CardSummary; /* 0x3C bytes */

/* the parts of a save file the list reads */
typedef struct {
    u8 pad0[0x10];
    s32 playFrames;
    char name[0x20];
    u8 pad34[0x54 - 0x34];
    struct {
        u8 pad0[0x46];
        u8 level;
        u8 pad47[0x25];
    } party[8];
    u8 pad3B4[0xD34 - 0x3B4];
    u8 members;
    u8 padD35[9];
    u8 away;
} CardSaveContents;

#define CARD_SAVE_DATA_SIZE 0xE84

/* a file's date, as syRtcGetDate fills it in */
typedef struct {
    u16 year;
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
    u8 pad7;
} CardDate;

#endif
