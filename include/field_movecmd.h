#ifndef FIELD_MOVECMD_H
#define FIELD_MOVECMD_H

#include "common.h"

/* Move commands: timed changes queued either on one object or on the global
 * list, run a frame at a time. They come from a fixed pool. */

typedef struct FldMoveCmdMove {
    f32 pos[3];
    f32 speed;
    f32 speed2;
} FldMoveCmdMove;

typedef struct FldMoveCmdK4 {
    s32 a;
    s32 b;
    f32 c;
    f32 d;
    s16 e;
} FldMoveCmdK4;

typedef struct FldMoveCmdFade {
    struct Part *part;
    s32 color;
    f32 from;
    f32 to;
    s16 time;
} FldMoveCmdFade;

typedef struct FldMoveCmd {
    s16 id;                     /* handed out in turn by FldMoveCmdAlloc */
    s8 kind;                    /* 0 moves an object, 1-4 are global */
    s8 type;                    /* for objects 2 moves to, 3 moves at a velocity */
    s8 state;                   /* 0 new, 2 cancelled, 3 finished */
    u8 flags;                   /* 0x10 and 0x20 for the caller's 1 and 2 */
    s16 frame;                  /* counted by the updates that need it */
    u8 pad8[4];
    union {
        FldMoveCmdMove move;
        struct {
            s32 a;
            s32 b;
            s16 c;
            s16 d;
        } i;
        struct {
            s32 a;
            f32 b;
            s16 c;
            s16 d;
        } f;
        FldMoveCmdK4 k4;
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

/* An object with a list of move commands: which list depends on its type. */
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
