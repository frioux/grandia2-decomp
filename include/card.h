/* The memory card screens of the title and field programs. */
#ifndef CARD_H
#define CARD_H

#include "common.h"

#define CARD_PORTS 2
#define CARD_SAVES 10       /* the save files looked for */
#define CARD_DEBUG_SAVES 23 /* and with the debug switch */

/* what mcGetDiskInfo fills in; the sizes are shown halved */
typedef struct {
    u8 unk0;
    u8 pad1[0x1F];
    u16 cardClusters;  /* a constant */
    u16 totalClusters; /* inferred: the second figure of the screen's "a / b" */
    u16 roomClusters;  /* what the boot's check compares */
    u16 freeClusters;  /* inferred: compared with the room a save needs */
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u16 unk2E;
    u16 unk30;
    u8 unk32;
    u8 unk33;
    u8 unk34;
    u8 unk35;
    u8 unk36;
    u8 unk37;
} CardDiskInfo; /* 0x38 bytes */

/* what the screen keeps of each port; the card library fills it */
typedef struct {
    s16 connected;
    u16 formatted;
    u32 result;      /* the last operation's */
    s32 progress;    /* the running operation's, out of */
    s32 progressMax;
    s32 operation;
    CardDiskInfo diskInfo;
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

/* the card library's answer to mcAnalyzeSaveImage */
typedef struct {
    u8 pad0[0x58];
    s32 contents;
} SaveImageInfo;

/* CardSummary.state (and a port's result), besides 0 for a save */
#define CARD_MSG_UNREADABLE 1
#define CARD_MSG_FAILED 2
#define CARD_ERR_NO_CARD 0xFFFFFF01     /* -255 */
#define CARD_ERR_DISCONNECTED 0xFFFFFF03 /* -253 */
#define CARD_ERR_OTHER_GAME (-0xBF)

/* gCardScreenPhase */
enum {
    CARD_PHASE_IDLE,        /* 0: the player moves about the screen */
    CARD_PHASE_CHECK,       /* waiting for the card */
    CARD_PHASE_READ,        /* reading the files one by one */
    CARD_PHASE_LISTED,
    CARD_PHASE_DRAW,
    CARD_PHASE_SHOWN,
    CARD_PHASE_LOAD,        /* the player chose to load */
    CARD_PHASE_CHANGE_PORT
};

/* what the player is being asked, in the low bits of D_00187B64 */
#define CARD_MODE_BROWSE 0xE800  /* choosing a file */
#define CARD_MODE_CONFIRM 0xE810 /* yes or no, to loading it */

#endif
