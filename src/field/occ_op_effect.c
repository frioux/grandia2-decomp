/* Occasion handlers: pulsing alpha, collapsing parts, wipes and rain. */
#pragma cc 991111-01
#include "common.h"
#include "field_occ.h"
#include "field_gph.h"
#include "field_chr.h"

typedef struct {
    s32 unk0;
    u32 flags;
    s32 unk8;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u8 unk30[0x2];
    u16 drawFlags;
    u8 unk34[0x2];
    u16 unk36;
    u16 attr;
    u16 gsFlags;
    f32 color[3];
    f32 ambient[3];
    f32 cullSphere[4];
} GphPart;

typedef struct {
    s32 unk0;
    s32 flags;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u16 partCount;
    u8 unk2E[0x4];
    u16 drawFlags;
    void *parts;
    u8 unk38[0x1C];
    f32 cullSphere[4];
    s32 motionMode;
    f32 blend;
} GphModel;

typedef f32 FVECTOR[3];

typedef struct {
    s16 unk0;
    s16 chrId;
    u16 aiMode;
    u16 collMask;
    s32 actFlags;
    s16 flags;
    s16 opTimer;
    s16 id;
    u8 stunAnim;
    u8 stunSpin;
    u8 unk14;
    u8 ctrlMode;
    u8 ladderState;
    u8 pad17;
    u8 unk18;
    u8 unk19;
    u8 stunTimer;
    u8 stunState;
    u8 unk1C[0x2];
    s16 unk1E;
    u8 unk20[0x8];
    s32 unk28;
    u32 blinkTimer;
    f32 speed;
    f32 radius;
    f32 unk38;
    f32 leaderDist;
    f32 unk40;
    f32 unk44;
    f32 motSpeed;
    s32 htaArea;
    s32 moveDir;
    s32 heading;
    s32 headingDeg;
    s8 area;
    s8 opState;
    s8 opPc;
    u8 mot;
    struct GphModel *model;
    struct FldMoveCmd *moveCmds;
    ChrMotTable *motTable;
    struct ChrTrail *trail;
    ChrEnemyWork *sense;
    ChrFaceAnim faceAnim;
    struct ChrTenantTrack *tracks[8][7];
    struct ChrTenantArea *areas[8];
    FVECTOR vel;
    FVECTOR unk190;
    FVECTOR moveTarget;
    u8 unk1A4[0x10];
    FVECTOR unk1C0;
    FldHpGauge hpGauge;
    ChrLook look[2];
    u16 wallHitMax;
    u8 unk216[0x2];
    u32 wallHits[0x142];
} ChrObj;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;

typedef struct {
    u16 kind;
    s16 x;
    s16 y;
} Sound;

typedef struct {
    f32 v[16];
} CamState;

typedef struct {
    s32 kind;
    u8 unk4[0x4];
    f32 values[8];
    f32 roll;
    s32 frames;
    u8 unk30[0x4];
} OccCam;

struct ChrObj *PartyGetMemberById(s32);
struct ChrObj *ChrTenantGet(u32);
struct GphModel *FldObjGet(s32);
void OccEnd(struct OccEntry *);
f32 OccEase(s32, f32);
struct GphPart *ChrModelFindPart(struct GphModel *, s32);
void ChrObjGetPositionOccOp(GphPart *, VuVec3 *);
f32 OccRandSpread(f32);
void ChrObjSetPositionOccOp(GphPart *, f32 *);
extern void GphWipeStop(Sound *);
extern void GphWipeStart(s16, s16, s16);
void FldRainStart(void *);
void FldRainGetSetup(CamState *, f32 *);
void FldRainSetSetup(CamState *, s32);
void FldRainUpdate(void);
void FldRainSetFlags(void *, s32);
void FldRainFree(void);

void OccAlphaPulseForwardStart(s16 *arg0) {
    OccEntry *obj = (OccEntry *)arg0;
    OccAlphaPulse *a = (( OccAlphaPulse *)((u8 *)(obj) + 0x20));
    s32 i;
    GphModel *m;
    s32 t;

    for (i = 0; i <= a->last; i++) {
        switch (a->target) {
        case 0:
            m = FldObjGet(a->id + i);
            break;
        case 1:
            m = *(GphModel **)((u8 *)ChrTenantGet(a->id + i) + 0xC);
            break;
        case 2:
            m = *(GphModel **)((u8 *)PartyGetMemberById(a->id + i) + 0x24);
            break;
        }
        if (m == ((void *)0)) {
            OccEnd(obj);
            return;
        }
        if (obj->flags & 0x200) {
            *(u16 *)((u8 *)m + 0x34) |= 1;
        } else {
            *(u16 *)((u8 *)m + 0x34) &= ~1;
        }
        t = *((u8 *)m + 0x36);
        a->start[i] = t;
        a->delta[i] = a->alpha - t;
        if (obj->flags & 0x100) {
            a->end[i] = a->alphaEnd;
        } else {
            a->end[i] = *((u8 *)m + 0x36);
        }
    }
    obj->timer = a->timeOut + (a->timeIn + a->hold);
    a->phase = 0;
    a->frame = 0;
}

void OccAlphaPulseForward(u8 *arg0) {
    OccAlphaPulse *a = (( OccAlphaPulse *)((u8 *)(arg0) + 0x20));
    f32 t;
    s32 i;
    GphModel *m;

    switch (a->phase) {
    case 0:
        if (++a->frame >= a->timeIn) {
            a->phase = 1;
            a->frame = a->hold;
        } else {
            t = OccEase(a->ease, (f32)a->frame / (f32)a->timeIn);
        }
        break;
    case 1:
        a->phase = 2;
    case 2:
        if (a->frame > 0) {
            a->frame--;
            break;
        }
        a->phase = 3;
        a->frame = 0;
        for (i = 0; i <= a->last; i++) {
            a->delta[i] = a->end[i] - a->alpha;
        }
    case 3:
        if (++a->frame >= a->timeOut) {
            a->phase = 4;
        } else {
            t = OccEase(a->ease, (f32)a->frame / (f32)a->timeOut);
        }
        break;
    case 4:
        break;
    }
    for (i = 0; i <= a->last; i++) {
        switch (a->target) {
        case 0:
            m = FldObjGet(a->id + i);
            break;
        case 1:
            m = *(GphModel **)((u8 *)ChrTenantGet(a->id + i) + 0xC);
            break;
        case 2:
            m = *(GphModel **)((u8 *)PartyGetMemberById(a->id + i) + 0x24);
            break;
        }
            switch (a->phase) {
            case 0:
                *((u8 *)m + 0x36) = a->start[i] + a->delta[i] * t;
                break;
            case 1:
                *((u8 *)m + 0x36) = a->alpha;
                break;
            case 3:
                *((u8 *)m + 0x36) = a->alpha + a->delta[i] * t;
                break;
            case 4:
                *((u8 *)m + 0x36) = a->end[i];
                break;
            }
    }
}

void OccAlphaPulseBackwardStart(OccEntry *o) {
    o->timer = o->params.alphaPulse.backTime;
}

void OccAlphaPulseBackward(void) {
}

void OccPartCollapseForwardStart(s16 *arg0) {
    OccEntry *obj = (OccEntry *)arg0;
    OccPartCollapse *a = (( OccPartCollapse *)((u8 *)(obj) + 0x20));
    VuVec3 v;
    GphModel *m;
    s32 i;
    s32 j;
    GphPart *o;

    obj->timer = a->time;
    if (a->expand == 0) {
        a->frame = 0;
    } else {
        a->frame = a->time;
    }
    m = FldObjGet(a->id);
    i = a->last - a->first;
    if (m == 0 || i >= 12) {
        OccEnd(obj);
        return;
    }
    j = 0;
    for (i = a->first; i <= a->last; i++, j++) {
        o = ChrModelFindPart(m, i);
        if (o == ((void *)0)) {
            OccEnd(obj);
            return;
        }
        ChrObjGetPositionOccOp(o, &v);
        a->pos[j][0] = v.x;
        a->pos[j][1] = v.y;
        a->pos[j][2] = v.z;
    }
}

void OccPartCollapseForward(u8 *arg0) {
    OccPartCollapse *a = (( OccPartCollapse *)((u8 *)(arg0) + 0x20));
    f32 v[3];
    GphModel *m;
    s32 st;
    s32 i;
    s32 j;
    s32 k;
    f32 f;
    GphPart *o;

    m = FldObjGet(a->id);
    if (a->expand == 0) {
        st = ++a->frame >= a->time;
    } else {
        st = 2;
        if (--a->frame != 0) {
            st = 0;
        }
    }
    j = 0;
    for (i = a->first; i <= a->last; i++, j++) {
        switch (st) {
        case 0:
            f = 1.0f - OccEase(a->ease, (f32)a->frame / (f32)a->time);
            v[0] = a->pos[j][0] * f;
            v[1] = a->pos[j][1] * f;
            v[2] = a->pos[j][2] * f;
            break;
        case 1:
            v[0] = 0.0f;
            v[1] = 0.0f;
            v[2] = 0.0f;
            break;
        case 2:
            v[0] = a->pos[j][0];
            v[1] = a->pos[j][1];
            v[2] = a->pos[j][2];
            break;
        }
        for (k = 0; k < 3; k++) {
            if (a->jitter[k] != 0) {
                v[k] += OccRandSpread(a->jitter[k]);
            }
        }
        ChrObjSetPositionOccOp(ChrModelFindPart(m, i), v);
    }
}

void OccPartCollapseBackwardStart(OccEntry *o) {
    o->timer = o->params.partCollapse.backTime + 1;
}

void OccPartCollapseBackward(s16 *arg0) {
    OccEntry *obj = (OccEntry *)arg0;
    OccPartCollapse *a = (( OccPartCollapse *)((u8 *)(obj) + 0x20));
    VuVec3 v;
    GphModel *m;
    s32 i;
    s32 j;
    GphPart *o;

    if (obj->timer <= 0) {
        m = FldObjGet(a->id);
        j = 0;
        for (i = a->first; i <= a->last; i++, j++) {
            if (a->expand == 0) {
                v.x = a->pos[j][0];
                v.y = a->pos[j][1];
                v.z = a->pos[j][2];
            } else {
                v.x = 0.0f;
                v.y = 0.0f;
                v.z = 0.0f;
            }
            ChrObjSetPositionOccOp(ChrModelFindPart(m, i), &v);
        }
    }
}

void OccWipeForward(u8 *object) {
    Sound *sound = (Sound *) (object + 0x20);

    if (sound->kind >= 2) {
        GphWipeStop(sound);
    } else {
        GphWipeStart(sound->x, sound->y, sound->kind);
    }
}

void OccRainForward(OccEntry *o) {
    OccCam *s = (OccCam *)o->params.raw;
    CamState cam;
    f32 extra[12];
    s32 i;
    s32 v;

    switch (((OccCam *)o->params.raw)->kind) {
    case 0:
        FldRainStart((u8 *)o + 0x24);
        if (s->frames > 0) {
            FldRainGetSetup(&cam, extra);
            v = cam.v[13];
            cam.v[13] = 0;
            FldRainSetSetup(&cam, 0x2000);
            for (i = 0; i < s->frames; i++) {
                FldRainUpdate();
            }
            cam.v[13] = v;
            FldRainSetSetup(&cam, 0x2000);
        }
        if (o->flags & 0x100) {
            FldRainSetFlags((u8 *)s + 0x30, 0xFFFF);
        }
        break;
    case 1:
        FldRainFree();
        break;
    case 2:
        FldRainGetSetup(&cam, extra);
        cam.v[1] = s->values[0];
        cam.v[2] = s->values[1];
        cam.v[3] = s->values[2];
        cam.v[4] = s->values[3];
        cam.v[5] = s->values[4];
        cam.v[6] = s->values[5];
        cam.v[7] = s->values[6];
        cam.v[8] = s->values[7];
        cam.v[13] = s->roll;
        FldRainSetSetup(&cam, 0xFFFF);
        if (o->flags & 0x100) {
            FldRainSetFlags((u8 *)o + 0x50, 0xFFFF);
        }
        break;
    }
}
