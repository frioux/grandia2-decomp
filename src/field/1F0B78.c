#include "common.h"
#include "field_occ.h"
#include "field_gph.h"
#include "field_chr.h"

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
f32 ChrModelGetAlpha(struct GphModel *);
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
struct OccCond;
struct OccEntry;
struct ChrObj *PartyGetMemberById(s32);
struct ChrObj *ChrTenantGet(u32);
struct GphModel *FldObjGet(s32);
void OccAlphaPulseForwardStart(s16 *);
void OccEnd(struct OccEntry *);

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

#include "field_occ.h"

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
