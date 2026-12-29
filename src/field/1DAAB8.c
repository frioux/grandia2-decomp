#include "common.h"
#include "slots.h"

typedef struct Vec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) Vec4;

typedef struct Model {
    u8 pad0[8];
    f32 pos[3];
    u8 pad14[4];
    s32 heading;
    u8 pad1C[0x1C];
    s16 motion;
    u8 pad3A[6];
    f32 frame;
} Model;

typedef struct Leader {
    u8 pad0[4];
    s8 state;
    u8 pad5[0x1F];
    Model *model;
} Leader;

typedef struct Set {
    s32 motion[5];
} Set;

typedef struct Chr {
    u8 pad0[2];
    s16 no;
    u16 state;
    u16 flags2;
    u16 flags;
    u8 padA[2];
    Model *model;
    u8 pad10[4];
    f32 speed;
    f32 vel[3];
    s32 heading;
    u8 pad28[0x1C];
    s8 style;
    s8 step;
    s8 turn;
    u8 pad47;
    s16 wait;
    u8 pad4A[6];
    Set set[1];
} Chr;

typedef struct Voice {
    u8 pad0[4];
    s8 state;
    u8 pad5[3];
} Voice;

typedef struct Voices {
    u8 pad0[0xC];
    Voice *voices;
} Voices;

typedef struct Game {
    u8 pad0[0x30];
    s8 alert;
    u8 pad31[0x52B];
    s8 mood[1];
} Game;

extern s32 gChrTenantSpecialSounds[];
extern s32 gChrTenantSpecialSounds2[];
extern Game *gSaveData;

Voices *SndGetManager(void);
s32 ChrTenantCheckLeaveArea(Chr *, s32);
void ChrTenantSoundFree(s32);
void ChrTenantSoundFreeSecond(s32);
s32 ChrTenantAiUpdate(Chr *, s32);
s32 ObjSetMotionNumberTenantAiModel(Model *, s16);
s32 ChrMotIsEnd(Model *);
Leader *PartyMemberGet(s32);
void ChrTenantOpFleeLeader(s32, Chr *, s32, s32);
void ChrTenantOpWalkToLeaderLocal(s32, Chr *, s32, s32);
s32 ChrTurnToPlayer(Chr *);
s32 ChrTenantSoundPlayAt(s16, f32 *);

/* Moves the companion that follows the leader and plays its sounds. */
void ChrTenantAiUpdateSpecial(Chr *c, s32 motion) {
    Vec4 d;
    Vec4 unused;
    Game *g = gSaveData;
    Leader *p;
    Voices *v;
    Voice *voice;
    Model *m;
    f32 len;
    s32 k = c->no - 0xF0;
    s32 frame = (s32)c->model->frame;
    s32 mood;

    v = SndGetManager();
    if (gChrTenantSpecialSounds[k] != -1) {
        voice = &v->voices[gChrTenantSpecialSounds[k]];
        if (voice->state != 3) {
            gChrTenantSpecialSounds[k] = -1;
        }
    }
    if (gChrTenantSpecialSounds2[k] != -1) {
        voice = &v->voices[gChrTenantSpecialSounds2[k]];
        if (voice->state != 3) {
            gChrTenantSpecialSounds2[k] = -1;
        }
    }
    if ((c->state != 0 && (c->flags2 & 2)) || ChrTenantCheckLeaveArea(c, motion)) {
        c->step = 0;
        c->turn = -1;
        c->wait = 0;
        c->state = 3;
        motion = c->set[c->style].motion[3];
        ChrTenantSoundFree(k);
        c->speed = 0;
        c->vel[0] = 0;
        c->vel[1] = 0;
        c->vel[2] = 0;
    }
    if (c->state == 0) {
        ChrTenantAiUpdate(c, c->set[c->style].motion[0]);
        return;
    }
    if (c->state == 3) {
        if (c->turn == -1) {
            if (c->model->motion != 5) {
                c->flags |= 0x40;
                ObjSetMotionNumberTenantAiModel(c->model, 5);
                c->model->frame = 0;
            } else if (ChrMotIsEnd(c->model)) {
                c->turn = 0;
                c->step = 0;
                c->flags &= 0xFFBF;
                c->wait = 0;
                ChrTenantAiUpdate(c, c->set[c->style].motion[3]);
            }
        } else {
            c->flags &= 0xFFBF;
            ChrTenantAiUpdate(c, c->set[c->style].motion[3]);
        }
    } else {
        c->speed = 0;
        c->vel[0] = 0;
        c->vel[1] = 0;
        c->vel[2] = 0;
        p = PartyMemberGet(0);
        d.x = p->model->pos[0] - c->model->pos[0];
        d.y = p->model->pos[1] - c->model->pos[1];
        d.z = p->model->pos[2] - c->model->pos[2];
        len = (*(f32 (**)(Vec4 *, Vec4 *))njInnerProductSlot)(&d, &d);
        len = njSqrt(len);
        if (c->state == 2 && c->wait > 0) {
            motion = c->set[c->style].motion[c->state];
            if (c->step == 0xC) {
                ChrTenantOpFleeLeader(motion, c, 0x14, 0x1E);
            }
            if (c->step == 0x7B) {
                ChrTenantOpWalkToLeaderLocal(motion, c, 0x14, 0x1E);
            }
        } else if (len <= 400.0f) {
            mood = *(c->no + g->mood);
            if (mood >= 5) {
                ChrTurnToPlayer(c);
                c->model->heading = (c->heading - 0x8000) & 0xFFFF;
                if (c->model->motion != 9) {
                    c->flags |= 0x40;
                    ObjSetMotionNumberTenantAiModel(c->model, 9);
                    c->model->frame = 0;
                }
            } else if (mood > 0 || g->alert > 0) {
                ChrTurnToPlayer(c);
                c->model->heading = (c->heading - 0x8000) & 0xFFFF;
                if (c->model->motion != 8) {
                    c->flags |= 0x40;
                    ObjSetMotionNumberTenantAiModel(c->model, 8);
                    c->model->frame = 0;
                }
            } else {
                c->step = 0;
                c->flags &= 0xFFBF;
                c->turn = 0;
                c->wait = 0;
                c->state = 2;
                ChrTenantOpFleeLeader(motion, c, 0x14, 0x1E);
            }
        } else if (len <= 800.0f) {
            if (*(c->no + g->mood) > 0 || g->alert > 0) {
                if (p->state == 3) {
                    ChrTurnToPlayer(c);
                    c->model->heading = (c->heading - 0x8000) & 0xFFFF;
                    if (c->model->motion != 5) {
                        c->flags |= 0x40;
                        ObjSetMotionNumberTenantAiModel(c->model, 5);
                        c->model->frame = 0;
                    }
                } else {
                    c->step = 0;
                    c->flags &= 0xFFBF;
                    c->turn = 0;
                    c->wait = 0;
                    c->state = 2;
                    ChrTenantOpWalkToLeaderLocal(motion, c, 0x14, 0x1E);
                    ChrTenantSoundFree(k);
                    gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3BB, c->model->pos);
                }
            } else if (p->state == 3) {
                c->step = 0;
                c->flags &= 0xFFBF;
                c->turn = 0;
                c->wait = 0;
                c->state = 2;
                ChrTenantOpFleeLeader(motion, c, 0x14, 0x1E);
                ChrTenantSoundFree(k);
                gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3B9, c->model->pos);
            } else if (c->model->motion != 0xA) {
                ChrTurnToPlayer(c);
                c->model->heading = (c->heading - 0x8000) & 0xFFFF;
                c->flags |= 0x40;
                ObjSetMotionNumberTenantAiModel(c->model, 0xA);
                c->model->frame = 0;
            }
        } else {
            c->state = 1;
            c->flags &= 0xFFBF;
            ChrTenantAiUpdate(c, c->set[c->style].motion[1]);
        }
    }
    if (c->flags & 0x40) {
        switch (c->model->motion) {
        case 5:
            if (c->model->frame == 0.0f) {
                ChrTenantSoundFree(k);
                gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3BA, c->model->pos);
            } else if (c->model->frame == 15.0f || c->model->frame == 33.0f || c->model->frame == 43.0f
                       || c->model->frame == 62.0f) {
                ChrTenantSoundFreeSecond(k);
                gChrTenantSpecialSounds2[k] = ChrTenantSoundPlayAt(0x3C0, c->model->pos);
            }
            break;
        case 8:
            if (c->model->frame == 0.0f) {
                ChrTenantSoundFree(k);
                gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3B7, c->model->pos);
            } else if (c->model->frame == 20.0f) {
                ChrTenantSoundFreeSecond(k);
                gChrTenantSpecialSounds2[k] = ChrTenantSoundPlayAt(0x3C1, c->model->pos);
            } else if (c->model->frame == 45.0f) {
                ChrTenantSoundFree(k);
                gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3B8, c->model->pos);
            }
            break;
        case 9:
            if (c->model->frame == 0.0f) {
                ChrTenantSoundFree(k);
                gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3B7, c->model->pos);
            } else if (c->model->frame == 20.0f || c->model->frame == 35.0f) {
                ChrTenantSoundFreeSecond(k);
                gChrTenantSpecialSounds2[k] = ChrTenantSoundPlayAt(0x3C1, c->model->pos);
            } else if (c->model->frame == 62.0f) {
                ChrTenantSoundFree(k);
                gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3B8, c->model->pos);
            }
            break;
        case 0xA:
            if (c->model->frame == 0.0f) {
                ChrTenantSoundFree(k);
                gChrTenantSpecialSounds[k] = ChrTenantSoundPlayAt(0x3BC, c->model->pos);
            } else if (c->model->frame == 50.0f || c->model->frame == 66.0f || c->model->frame == 76.0f) {
                ChrTenantSoundFreeSecond(k);
                gChrTenantSpecialSounds2[k] = ChrTenantSoundPlayAt(0x3BE, c->model->pos);
            }
            break;
        }
    } else {
        switch (c->model->motion) {
        case 3:
        case 4:
            if (frame % 18 == 0) {
                ChrTenantSoundFree(k);
                ChrTenantSoundFreeSecond(k);
                gChrTenantSpecialSounds2[k] = ChrTenantSoundPlayAt(0x3BD, c->model->pos);
            }
            break;
        }
    }
}
