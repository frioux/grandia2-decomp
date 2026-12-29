#include "common.h"

typedef struct OccEntry {
    s16 timer;
    s16 state;
    u8 pad4[0x12];
    u16 flags;
    u8 pad18[8];
} OccEntry;

typedef struct OccExit {
    u8 pad0[4];
    s16 type;
    s16 time;
    s16 dir;
    u8 padA[2];
    f32 x;
    f32 z;
    s8 snd1;
    s8 snd2;
    s16 wait;
    s16 count;
} OccExit;

typedef struct ExitModel {
    u8 pad0[8];
    f32 pos[3];
} ExitModel;

typedef struct ExitChr {
    u8 pad0[0x14];
    f32 vel[3];
    u8 pad20[4];
    ExitModel *model;
} ExitChr;

extern s32 D_00239424;

void OccEnd(OccEntry *);
ExitChr *PartyMemberGet(s32);
s32 EvtFlagSetByType(s16, s16, s32);
void FldMoveCmdGlobalAdd23(void);
s32 ScriptFlagTestBit(s32, s32, s32);
void PartyGetMemberById(s32);
void FldMoveCmdGlobalAdd11(s32, s32);
void FldMoveCmdGlobalAdd12(s32, f32);
s32 SndAlloc(s32);
void SndPlay(s32, s32);
void FldInputLockSet(s32, s32);
void FldObjMoveToDirect(ExitChr *, f32 *, s32, f32);

void OccMapJumpForwardStart(OccEntry *o) {
    OccExit *s = (OccExit *)((u8 *)(o) + 0x20);
    ExitChr *e;
    s32 type;
    s32 time;
    f32 pos[3];

    if (D_00239424 < 10) {
        OccEnd(o);
        return;
    }
    e = PartyMemberGet(0);
    EvtFlagSetByType(1, 0xC5, 1);
    FldMoveCmdGlobalAdd23();
    s->snd1 = 0;
    s->snd2 = 0;
    if (o->flags & 0x400) {
        if (ScriptFlagTestBit(0x19, 2, 1) != 0) {
            EvtFlagSetByType(1, 0xCD, 0);
            s->snd1 = 1;
        }
        if (ScriptFlagTestBit(0x19, 1, 1) != 0) {
            EvtFlagSetByType(1, 0xCE, 0);
            s->snd2 = 1;
            PartyGetMemberById(9);
        }
    } else {
        s->snd1 = 0;
        s->snd2 = 0;
    }
    if (o->flags & 0x100) {
        time = s->time;
        type = s->type;
    } else {
        time = 0x1E;
        type = 1;
    }
    o->timer = time + 2;
    s->wait = time + 2;
    s->count = 0;
    switch (type) {
    case 0:
        break;
    case 1:
        FldMoveCmdGlobalAdd11(0, 0);
        FldMoveCmdGlobalAdd12(time, 1.0f);
        break;
    case 2:
        FldMoveCmdGlobalAdd11(0xFFFFFF, 0);
        FldMoveCmdGlobalAdd12(time, 1.0f);
        break;
    case 3:
        s->wait = 2;
        SndPlay(SndAlloc(0xF), 0xF);
        return;
    }
    FldInputLockSet(0, 1);
    e->vel[0] = 0;
    e->vel[1] = 0;
    e->vel[2] = 0;
    pos[0] = e->model->pos[0];
    pos[1] = e->model->pos[1];
    pos[2] = e->model->pos[2];
    switch (s->dir) {
    case 1:
        pos[2] -= 1000.0f;
        break;
    case 2:
        pos[0] -= 1000.0f;
        pos[2] -= 1000.0f;
        break;
    case 3:
        pos[0] -= 1000.0f;
        break;
    case 4:
        pos[0] -= 1000.0f;
        pos[2] += 1000.0f;
        break;
    case 5:
        pos[2] += 1000.0f;
        break;
    case 6:
        pos[0] += 1000.0f;
        pos[2] += 1000.0f;
        break;
    case 7:
        pos[0] += 1000.0f;
        break;
    case 8:
        pos[0] += 1000.0f;
        pos[2] -= 1000.0f;
        break;
    case 9:
        pos[0] = s->x;
        pos[2] = s->z;
        break;
    case 0:
        break;
    }
    if (s->dir != 0) {
        FldObjMoveToDirect(e, pos, 0, 10.0f);
    }
}
