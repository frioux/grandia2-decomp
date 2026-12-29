/* Occasion handlers: scripts, map jumps and moving objects. */
#include "common.h"
#include "field_occ.h"
#include "field_party.h"

typedef struct {
    u16 msg;
    u16 pad2;
    f32 pos[3];
} OccMsg;

typedef struct {
    u8 unk0[0x4];
    s16 type;
    s16 time;
    s16 dir;
    u8 unkA[0x2];
    f32 x;
    f32 z;
    s8 snd1;
    s8 snd2;
    s16 wait;
    s16 count;
} OccExit;

typedef struct {
    s16 map;
    s16 entry;
    s16 battle;
    u8 unk6[0x4];
    u8 point;
    u8 unkB[0x9];
    s8 showPanel;
    s8 showFade;
    s16 wait;
    s16 frame;
} OccWarp;

typedef struct {
    u8 unk0[0xC];
    f32 yaw;
} WarpCam;

typedef struct {
    u8 unk0[0x8];
    f32 pos[3];
} MovePos;

typedef struct {
    u8 unk0[0x10];
    MovePos *model;
} MoveArea;

typedef struct {
    u8 unk0[0x14];
    f32 pos[2];
} MoveFlare;

typedef struct {
    s16 a;
    s16 b;
} MoveCam;

typedef f32 Vec4[4] __attribute__((aligned(16)));

typedef union VecU {
    f32 f[3];
    s16 h[6];
} VecU;

s32 MsgBlocksPlay(void);
void MsgRequest(u16, s32);
f32 FldCalcYaw(f32 *, f32 *);
extern s32 gFieldPlayFrames;
void OccEnd(OccEntry *);
s32 EvtFlagSetByType(s16, s16, s32);
void FldMoveCmdGlobalAdd23(void);
s32 ScriptFlagTestBit(s32, s32, s32);
void PartyGetMemberById(s32);
void FldMoveCmdGlobalAdd11(s32, s32);
void FldMoveCmdGlobalAdd12(s32, f32);
s32 SndAlloc(s32);
void SndPlay(s32, s32);
void FldInputLockSet(s32, s32);
void FldObjMoveToDirect(FieldActor *, f32 *, s32, f32);
extern u8 *gSaveData;
extern s32 gCamAngleYaw;
extern f32 gCamEntryYawOffset;
WarpCam *FldCamConfigGet(void);
MoveFlare *FldBgFindById(s16);
s32 FieldBattleTransitionTick(void);
void GuestPerchStep(s32);
void GuestAttachStep(s32);
void GuestPerchEnd(void);
void GuestAttachEnd(void);
void FldRainFree(void);
void FieldMapRequest(s32, s32);
void *FldObjGet(s32);
void *ChrModelFindPart(void *, s32);
void ChrObjGetPositionOccOp(void *, f32 *);
void ObjGetPositionOccOp(void *, f32 *);
void *EvtAreaGet(s32);
void EvtAreaGetPosOccOp(void *, f32 *);
void *FldPointLightGet(s32);
void LightGetPositionOccOp(void *, f32 *);
MoveArea *FldTreasureGet(s16);
void FldLensFlareSetOn(s32);
void FldLensFlareGet(s16 *, s16 *, f32 *, f32 *);
void ChrObjSetPositionOccOp(void *, f32 *);
void ObjMoveToOccOp(void *, f32 *);
void EvtAreaSetPosOccOp(void *, f32 *);
void LightSetPositionOccOp(void *, f32 *);
void FldLensFlareSet(f32 *);
void FldLensFlareSetOffset(f32 *);
void OccInterpVec(OccEntry *, f32 *);

void OccScriptForward(OccEntry *o) {
    OccMsg *s = (OccMsg *)o->params.raw;
    FieldActor *e;
    s32 unused[4];

    if (MsgBlocksPlay() == 1) {
        return;
    }
    MsgRequest(s->msg, 0);
    if (o->flags & 0x100) {
        e = PartyMemberGet(0);
        e->direction = (s32)(FldCalcYaw(s->pos, e->model->pos) * 65536.0 / 360.0);
        e->vector[0] = 0;
        e->vector[1] = 0;
        e->vector[2] = 0;
    }
    o->state = 0;
    o->flags &= ~0x30;
}

void OccMapJumpForwardStart(OccEntry *o) {
    OccExit *s = (OccExit *)o->params.raw;
    FieldActor *e;
    s32 type;
    s32 time;
    f32 pos[3];

    if (gFieldPlayFrames < 10) {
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
    e->vector[0] = 0;
    e->vector[1] = 0;
    e->vector[2] = 0;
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

void OccMapJumpForward(OccEntry *o) {
    OccWarp *s = (OccWarp *)o->params.raw;
    if (--s->wait > 0) {
        switch ((o->flags & 0x100) ? s->battle : 1) {
        case 0:
        case 1:
        case 2:
            break;
        case 3:
            if (FieldBattleTransitionTick() == 0) {
                s->wait = 2;
                o->timer = 2;
            }
            break;
        }
        if (s->showFade) {
            GuestPerchStep(s->frame);
        }
        if (s->showPanel) {
            GuestAttachStep(s->frame);
        }
        s->frame++;
    } else {
        WarpCam *cam = FldCamConfigGet();
        PartyMemberGet(0);
        gCamEntryYawOffset = (double)gCamAngleYaw * 360.0 * (1.0 / 65536.0) - cam->yaw;
        if (gCamEntryYawOffset > 180.0f) {
            gCamEntryYawOffset -= 360.0f;
        } else if (gCamEntryYawOffset < -180.0f) {
            gCamEntryYawOffset += 360.0f;
        }
        o->state = 0;
        o->flags &= ~0x30;
        if (s->showFade) {
            GuestPerchEnd();
        }
        if (s->showPanel) {
            GuestAttachEnd();
        }
        FldRainFree();
        gSaveData[0x668] = s->point;
        FieldMapRequest(s->map, s->entry);
    }
}

void OccMoveForwardStart(OccEntry *o) {
    OccMove *s = (OccMove *)o->params.raw;
    void *m;
    MovePos *p;
    MoveFlare *f;
    MoveArea *a;

    o->timer = s->time;
    switch (s->ease) {
    case 0:
        s->delta[0] = s->to[0];
        s->delta[1] = s->to[1];
        s->delta[2] = s->to[2];
        s->count = s->interval;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        switch (((OccMove *)o->params.raw)->target) {
        case 0:
            m = FldObjGet(s->id);
            if (m == 0) {
                goto fail;
            }
            if (o->flags & 0x100) {
                void *part = ChrModelFindPart(m, s->part);
                if (part == 0) {
                    goto fail;
                }
                ChrObjGetPositionOccOp(part, s->from);
            } else {
                ObjGetPositionOccOp(m, s->from);
            }
            break;
        case 1: {
            void *e = EvtAreaGet(s->id);
            if (e == 0) {
                goto fail;
            }
            EvtAreaGetPosOccOp(e, s->from);
            break;
        }
        case 3: {
            void *l = FldPointLightGet(s->id);
            if (l == 0) {
                goto fail;
            }
            LightGetPositionOccOp(l, s->from);
            break;
        }
        case 4:
            f = FldBgFindById(s->id);
            if (f == 0) {
                goto fail;
            }
            s->from[0] = f->pos[0];
            s->from[1] = f->pos[1];
            s->from[2] = 0;
            break;
        case 5:
            a = FldTreasureGet(s->id);
            if (a == 0) {
        fail:
                OccEnd(o);
                return;
            }
            p = a->model;
            s->from[0] = p->pos[0];
            s->from[1] = p->pos[1];
            s->from[2] = p->pos[2];
            break;
        case 6: {
            f32 v[4];
            f32 w[4];
            s16 cam[2];
            FldLensFlareSetOn(0);
            FldLensFlareGet(&cam[0], &cam[1], v, w);
            s->from[0] = v[0];
            s->from[1] = v[1];
            s->from[2] = v[2];
            break;
        }
        case 7: {
            f32 v[4];
            f32 w[4];
            s16 cam[2];
            FldLensFlareSetOn(1);
            FldLensFlareGet(&cam[0], &cam[1], v, w);
            s->from[0] = w[0];
            s->from[1] = w[1];
            s->from[2] = 0;
            break;
        }
        }
        s->delta[0] = s->to[0] - s->from[0];
        s->delta[1] = s->to[1] - s->from[1];
        s->delta[2] = s->to[2] - s->from[2];
        s->count = 0;
        break;
    }
    if (s->sound > 0) {
        SndPlay(SndAlloc(s->sound), s->sound);
    }
}

static inline void AddAccel(f32 *d, f32 *accel) {
    s32 k;
    for (k = 0; k < 3; k++) {
        if (d[k] != 0.0f) {
            d[k] += *accel;
        }
    }
}

void OccMoveForward(OccEntry *o) {
    OccMove *s = (OccMove *)o->params.raw;
    Vec4 v;
    Vec4 eye1;
    Vec4 at1;
    s16 cam1[2];
    Vec4 eye2;
    Vec4 at2;
    s16 cam2[4];
    Vec4 eye3;
    Vec4 at3;
    s16 cam4[2];
    void *model;
    MoveFlare *f;
    MovePos *a;
    s32 i;
    s32 k;

    switch (s->ease) {
    case 0:
        if (s->count > 0) {
            s->count--;
            o->timer++;
            break;
        }
        switch (((OccMove *)o->params.raw)->target) {
        case 0:
            if (o->flags & 0x100) {
                model = FldObjGet(s->id);
                if (model == 0) {
                    return;
                }
                for (i = s->part; i <= s->last; i++) {
void *p = ChrModelFindPart(model, i);
                    if (p != 0) {
                        ChrObjGetPositionOccOp(p, v);
                        for (k = 0; k < 3; k++) {
                            if (s->delta[k] != 0.0f) {
                                v[k] += s->delta[k];
                            }
                        }
                        ChrObjSetPositionOccOp(p, v);
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                    void *m = FldObjGet(s->id + i);
                    if (m != 0) {
                        ObjGetPositionOccOp(m, v);
                        for (k = 0; k < 3; k++) {
                            if (s->delta[k] != 0.0f) {
                                v[k] += s->delta[k];
                            }
                        }
                        ObjMoveToOccOp(m, v);
                    }
                }
            }
            break;
        case 1:
            for (i = 0; i <= s->last; i++) {
                void *m = EvtAreaGet(s->id + i);
                if (m != 0) {
                    EvtAreaGetPosOccOp(m, v);
                    for (k = 0; k < 3; k++) {
                        if (s->delta[k] != 0.0f) {
                            v[k] += s->delta[k];
                        }
                    }
                    EvtAreaSetPosOccOp(m, v);
                }
            }
            break;
        case 3:
            for (i = 0; i <= s->last; i++) {
                void *m = FldPointLightGet(s->id + i);
                if (m != 0) {
                    LightGetPositionOccOp(m, v);
                    for (k = 0; k < 3; k++) {
                        if (s->delta[k] != 0.0f) {
                            v[k] += s->delta[k];
                        }
                    }
                    LightSetPositionOccOp(m, v);
                }
            }
            break;
        case 4:
            f = FldBgFindById(s->id);
            for (k = 0; k < 2; k++) {
                f->pos[k] += s->delta[k];
            }
            break;
        case 5:
            for (i = 0; i <= s->last; i++) {
                MoveArea *area = FldTreasureGet(s->id + i);
                if (area != 0) {
                    a = area->model;
                    a->pos[0] += s->delta[0];
                    a->pos[1] += s->delta[1];
                    a->pos[2] += s->delta[2];
                }
            }
            break;
        case 6:
            FldLensFlareSetOn(0);
            FldLensFlareGet(&cam1[0], &cam1[1], eye1, at1);
            if (__builtin_fabsf(s->to[0]) >= 0.1) {
                eye1[0] += s->delta[0];
            }
            if (__builtin_fabsf(s->to[1]) >= 0.1) {
                eye1[1] += s->delta[1];
            }
            if (__builtin_fabsf(s->to[2]) >= 0.1) {
                eye1[2] += s->delta[2];
            }
            FldLensFlareSet(eye1);
            break;
        case 7:
            FldLensFlareSetOn(1);
            FldLensFlareGet(&cam2[0], &cam2[1], eye2, at2);
            at2[0] += s->delta[0];
            at2[1] += s->delta[1];
            FldLensFlareSetOffset(at2);
            break;
        case 2:
            break;
        }
        for (k = 0; k < 3; k++) {
            VecU *d = (VecU *)s->delta;
            if (d->f[k] != 0.0f) {
                d->f[k] += s->accel;
            }
        }
        s->count = s->interval;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        OccInterpVec(o, v);
        switch (((OccMove *)o->params.raw)->target) {
        case 0:
        {
            void *h = FldObjGet(s->id);
            if (o->flags & 0x100) {
                ChrObjSetPositionOccOp(ChrModelFindPart(h, s->part), v);
            } else {
                ObjMoveToOccOp(h, v);
            }
            break;
        }
        case 1:
            EvtAreaSetPosOccOp(EvtAreaGet(s->id), v);
            break;
        case 2:
            break;
        case 3:
            LightSetPositionOccOp(FldPointLightGet(s->id), v);
            break;
        case 4:
            f = FldBgFindById(s->id);
            f->pos[0] = v[0];
            f->pos[1] = v[1];
            break;
        case 5:
        {
            MoveArea *ar = FldTreasureGet(s->id);
            ar->model->pos[0] = v[0];
            ar->model->pos[1] = v[1];
            ar->model->pos[2] = v[2];
            break;
        }
        case 6:
            FldLensFlareGet(&cam2[2], &cam2[3], eye2, eye1);
            if (__builtin_fabsf(s->to[0]) >= 0.1) {
                eye2[0] = v[0];
            }
            if (__builtin_fabsf(s->to[1]) >= 0.1) {
                eye2[1] = v[1];
            }
            if (__builtin_fabsf(s->to[2]) >= 0.1) {
                eye2[2] = v[2];
            }
            FldLensFlareSet(eye2);
            break;
        case 7:
            FldLensFlareGet(&cam4[0], &cam4[1], eye3, at3);
            at3[0] = v[0];
            at3[1] = v[1];
            FldLensFlareSetOffset(at3);
            break;
        }
        break;
    }
}

void OccMoveBackwardStart(OccEntry *o) {
    OccTween *p = &o->params.tween;

    o->timer = p->time;
    if (p->ease == 0) {
        p->count = p->interval;
    }
    if (p->seBackward > 0) {
        SndPlay(SndAlloc(p->seBackward), p->seBackward);
    }
}

void OccMoveBackward(OccEntry *o) {
    OccMove *s = (OccMove *)o->params.raw;
    Vec4 v;
    Vec4 eye1;
    Vec4 at1;
    s16 cam1[2];
    Vec4 eye2;
    Vec4 at2;
    s16 cam2[4];
    Vec4 eye3;
    Vec4 at3;
    s16 cam4[2];
    void *model;
    MoveFlare *f;
    MovePos *a;
    s32 i;
    s32 k;

    switch (s->ease) {
    case 0:
        if (s->count > 0) {
            s->count--;
            o->timer++;
            break;
        }
        for (k = 0; k < 3; k++) {
            VecU *d = (VecU *)((u8 *)o + 0x50);
            if (d->f[k] != 0.0f) {
                d->f[k] -= s->accel;
            }
        }
        switch (s->target) {
        case 0:
            if (o->flags & 0x100) {
                model = FldObjGet(s->id);
                if (model == 0) {
                    return;
                }
                for (i = s->part; i <= s->last; i++) {
                    void *p = ChrModelFindPart(model, i);
                    if (p != 0) {
                        ChrObjGetPositionOccOp(p, v);
                        for (k = 0; k < 3; k++) {
                            if (((OccMove *)o->params.raw)->delta[k] != 0.0f) {
                                v[k] -= ((OccMove *)o->params.raw)->delta[k];
                            }
                        }
                        ChrObjSetPositionOccOp(p, v);
                    }
                }
            } else {
                for (i = 0; i < s->last + 1; i++) {
                    void *m = FldObjGet(s->id + i);
                    if (m != 0) {
                        ObjGetPositionOccOp(m, v);
                        for (k = 0; k < 3; k++) {
                            if (((OccMove *)o->params.raw)->delta[k] != 0.0f) {
                                v[k] -= ((OccMove *)o->params.raw)->delta[k];
                            }
                        }
                        ObjMoveToOccOp(m, v);
                    }
                }
            }
            break;
        case 1:
            for (i = 0; i <= s->last; i++) {
                void *m = EvtAreaGet(s->id + i);
                if (m != 0) {
                    EvtAreaGetPosOccOp(m, v);
                    for (k = 0; k < 3; k++) {
                        if (((OccMove *)o->params.raw)->delta[k] != 0.0f) {
                            v[k] -= ((OccMove *)o->params.raw)->delta[k];
                        }
                    }
                    EvtAreaSetPosOccOp(m, v);
                }
            }
            break;
        case 3:
            for (i = 0; i <= s->last; i++) {
                void *m = FldPointLightGet(s->id + i);
                if (m != 0) {
                    LightGetPositionOccOp(m, v);
                    for (k = 0; k < 3; k++) {
                        if (((OccMove *)o->params.raw)->delta[k] != 0.0f) {
                            v[k] -= ((OccMove *)o->params.raw)->delta[k];
                        }
                    }
                    LightSetPositionOccOp(m, v);
                }
            }
            break;
        case 4:
            f = FldBgFindById(s->id);
            for (k = 0; k < 2; k++) {
                f->pos[k] -= ((OccMove *)o->params.raw)->delta[k];
            }
            break;
        case 5:
            for (i = 0; i <= s->last; i++) {
                MoveArea *area = FldTreasureGet(s->id + i);
                if (area != 0) {
                    a = area->model;
                    a->pos[0] -= s->delta[0];
                    a->pos[1] -= s->delta[1];
                    a->pos[2] -= s->delta[2];
                }
            }
            break;
        case 6:
            FldLensFlareGet(&cam1[0], &cam1[1], eye1, at1);
            if (__builtin_fabsf(s->to[0]) >= 0.1) {
                eye1[0] -= s->delta[0];
            }
            if (__builtin_fabsf(s->to[1]) >= 0.1) {
                eye1[1] -= s->delta[1];
            }
            if (__builtin_fabsf(s->to[2]) >= 0.1) {
                eye1[2] -= s->delta[2];
            }
            FldLensFlareSet(eye1);
            break;
        case 7:
            FldLensFlareGet(&cam2[0], &cam2[1], eye2, at2);
            at2[0] -= s->delta[0];
            at2[1] -= s->delta[1];
            FldLensFlareSetOffset(at2);
            break;
        case 2:
            break;
        }
        s->count = s->interval;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        OccInterpVec(o, v);
        switch (((OccMove *)o->params.raw)->target) {
        case 0:
        {
            void *h = FldObjGet(s->id);
            if (o->flags & 0x100) {
                ChrObjSetPositionOccOp(ChrModelFindPart(h, s->part), v);
            } else {
                ObjMoveToOccOp(h, v);
            }
            break;
        }
        case 1:
            EvtAreaSetPosOccOp(EvtAreaGet(s->id), v);
            break;
        case 2:
            break;
        case 3:
            LightSetPositionOccOp(FldPointLightGet(s->id), v);
            break;
        case 4:
            f = FldBgFindById(s->id);
            f->pos[0] = v[0];
            f->pos[1] = v[1];
            break;
        case 5:
        {
            MoveArea *ar = FldTreasureGet(s->id);
            ar->model->pos[0] = v[0];
            ar->model->pos[1] = v[1];
            ar->model->pos[2] = v[2];
            break;
        }
        case 6:
            FldLensFlareGet(&cam2[2], &cam2[3], eye2, eye1);
            if (__builtin_fabsf(s->to[0]) >= 0.1) {
                eye2[0] = v[0];
            }
            if (__builtin_fabsf(s->to[1]) >= 0.1) {
                eye2[1] = v[1];
            }
            if (__builtin_fabsf(s->to[2]) >= 0.1) {
                eye2[2] = v[2];
            }
            FldLensFlareSet(eye2);
            break;
        case 7:
            FldLensFlareGet(&cam4[0], &cam4[1], eye3, at3);
            at3[0] = v[0];
            at3[1] = v[1];
            FldLensFlareSetOffset(at3);
            break;
        }
        break;
    }
}
