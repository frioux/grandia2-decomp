#ifndef FIELD_MOVECMD_H
#define FIELD_MOVECMD_H

#include "common.h"

/* Move commands: timed changes queued either on one object or on the global
 * list, run a frame at a time. They come from a fixed pool. */

/* FldMoveCmd.kind: what a command changes, and which update runs it */
#define MOVE_CMD_OBJECT 0       /* a character, on its own list */
#define MOVE_CMD_FADE 1         /* the screen fade */
#define MOVE_CMD_PARTY 2
#define MOVE_CMD_LIGHT 3
#define MOVE_CMD_MODEL 4        /* a model's colour */

/* FldMoveCmd.state */
#define MOVE_CMD_NEW 0
#define MOVE_CMD_RUNNING 1
#define MOVE_CMD_CANCELLED 2
#define MOVE_CMD_DONE 3

typedef struct FldMoveCmdMove {
    f32 pos[3];
    f32 speed;      /* for a pulsing light, its period in frames */
    f32 speed2;     /* and how long it lasts, 0 for good */
} FldMoveCmdMove;

typedef struct FldMoveCmdParty {
    s32 time;       /* frames left */
    s32 member;
} FldMoveCmdParty;

typedef union FldMoveCmdColor {
    u32 w;
    struct {
        u8 r;
        u8 g;
        u8 b;
        u8 a;
    } c;
} FldMoveCmdColor;

typedef struct FldMoveCmdScreenFade {
    FldMoveCmdColor color;
    f32 level;
    s16 frames;
    s16 unkA;       /* cleared; no reader found */
} FldMoveCmdScreenFade;

typedef struct FldMoveCmdFade {
    struct ChrModel *model;
    s32 color;      /* 0xRRGGBB */
    f32 from;       /* intensities */
    f32 to;
    s16 time;
} FldMoveCmdFade;

typedef struct FldMoveCmd {
    s16 id;                     /* handed out in turn by FldMoveCmdAlloc */
    s8 kind;                    /* MOVE_CMD_*; all but objects are on the global list */
    s8 type;                    /* for objects 2 moves to, 3 moves at a velocity */
    s8 state;                   /* MOVE_CMD_NEW... */
    u8 flags;                   /* 0x10 and 0x20 for the caller's 1 and 2 */
    s16 frame;                  /* counted by the updates that need it */
    u8 pad8[4];
    union {
        FldMoveCmdMove move;
        FldMoveCmdParty party;
        FldMoveCmdScreenFade screen;
        FldMoveCmdFade fade;
    } u;
    u8 pad20[4];
    struct FldMoveCmd *next;
} FldMoveCmd;

typedef struct FldMoveCmdSlot {
    s32 used;
    FldMoveCmd cmd;
} FldMoveCmdSlot;

typedef struct FldMoveCmdPool {
    s32 count;
    FldMoveCmdSlot slots[1];
} FldMoveCmdPool;

/* A character with a list of move commands: a party member (FieldActor.moves)
 * or a tenant (TenantChr.moves), told apart by the first halfword. */
#define FLD_CHR_PARTY 0x14
typedef struct FldMoveCmdOwner {
    s16 type;
    u8 pad2[0x2A];
    FldMoveCmd *moveCmds;       /* at 0x2C: used when type is 0x14 */
    u8 pad30[0x88];
    FldMoveCmd *otherMoveCmds;
} FldMoveCmdOwner;

FldMoveCmd *FldMoveCmdAlloc(void);
void FldMoveCmdFree(FldMoveCmd *cmd);
s32 FldMoveCmdGlobalCancel(s16 id);
s32 FldMoveCmdGlobalCancelKind(s32 kind, s32 type);
void FldMoveCmdGlobalAppend(FldMoveCmd *cmd);
void FldObjMoveCmdAppend(FldMoveCmdOwner *owner, FldMoveCmd *cmd);

#endif
