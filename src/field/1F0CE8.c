#include "common.h"
#include "field_gph.h"
#include "field_chr.h"
#pragma cc 991111-01

typedef struct GphPart {
    s32 unk0;
    u32 flags;
    s32 unk8;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u8 pad30[2];
    u16 drawFlags;
    u8 pad34[2];
    u16 unk36;
    u16 attr;
    u16 gsFlags;
    f32 color[3];
    f32 ambient[3];
    f32 cullSphere[4];
} GphPart;

typedef struct GphModel {
    s32 unk0;
    s32 flags;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u16 partCount;
    u8 pad2E[4];
    u16 drawFlags;
    void *parts;
    u8 pad38[0x1C];
    f32 cullSphere[4];
    s32 motionMode;
    f32 blend;
} GphModel;

struct ChrFaceAnim;
void ChrModelSetAlpha(struct GphModel *, f32);
struct ChrEnemyWork;
struct ChrMotTable;
struct ChrObj;
struct ChrTenantArea;
struct ChrTenantTrack;
struct ChrTrail;
struct FldCharDef;
struct FldEncGroup;
struct FldHpGauge;
struct FldMoveCmd;
struct ChrObj *PartyGetMemberById(s32);
struct ChrObj *ChrTenantGet(u32);
struct GphModel *FldObjGet(s32);
void OccAlphaPulseForward(u8 *);
f32 OccEase(s32, f32);

typedef f32 FVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

struct ChrTenantArea;

struct ChrTrail;

struct ChrTenantTrack;

struct FldMoveCmd;

struct ChrObj;

typedef struct ChrObj {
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
    u8 pad1C[2];
    s16 unk1E;
    u8 pad20[8];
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
    u8 pad1B0[0x10];
    FVECTOR unk1C0;
    FldHpGauge hpGauge;
    ChrLook look[2];
    u16 wallHitMax;
    u8 pad226[2];
    u32 wallHits[0x142];
} ChrObj;

typedef struct OccAlphaPulse {
    s16 ease;
    s16 target;
    s16 id;
    s16 last;
    s16 alpha;
    s16 timeIn;
    u16 alphaEnd;
    s16 timeOut;
    s16 hold;
    u16 backTime;
    s16 start[8];
    s16 end[8];
    s16 phase;
    s16 frame;
    s16 delta[8];
} OccAlphaPulse;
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
