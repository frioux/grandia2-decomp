#include "common.h"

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

typedef f32 FVECTOR[3];
typedef s32 IVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

typedef struct ChrFaceAnim {
    u8 face;
    u8 mode;
    u16 blinkStep;
    u16 blinkTimer;
    u16 stepTimer;
    s32 *faces;
} ChrFaceAnim;

struct ChrTenantArea;

struct ChrTrail;

struct ChrTenantTrack;

struct FldMoveCmd;

struct ChrObj;

typedef struct ChrMotTable {
    s32 count;
    s32 slots[63];
} ChrMotTable;

typedef struct FldCharDef {
    s32 kind;
    u16 seInterval;
    s16 seIntervalRand;
    s16 se;
    s16 alertSe;
    u8 cost;
    u8 padD[7];
    u8 unk14;
    u8 unk15;
    u8 pad16[2];
    u8 unk18;
    u8 unk19;
    u8 pad1A[2];
} FldCharDef;

typedef struct FldEncSlot {
    u16 defNo;
    u16 kind;
    u8 count;
    u8 level;
} FldEncSlot;

typedef struct FldEncGroup {
    u8 cost;
    u8 count;
    FldEncSlot slots[4];
} FldEncGroup;

typedef struct ChrEnemyWork {
    FldEncGroup *group;
    FldCharDef *charDef;
    s16 unk8;
    s16 range;
    s16 fov;
    s16 unkE;
    s16 flagId;
    s16 seTimer;
    u8 pad14[8];
    u16 flags;
    u8 pad1E[0x22];
} ChrEnemyWork;

typedef struct FldHpGauge {
    u8 flag;
    u8 pad1[3];
    f32 animT;
    s32 shown;
    s32 cur;
    s32 max;
} FldHpGauge;

typedef struct ChrLook {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 pad5[3];
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} ChrLook;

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

typedef struct MotModel {
    u8 pad0[0x44];
    f32 speed;
} MotModel;

typedef struct MotChr {
    u8 pad0[8];
    u16 flags;
    u16 actFlags;
    MotModel *model;
    u8 pad10[0x14];
    MotModel *model2;
} MotChr;

void OccEnd(OccEntry *);
MotModel *func_0020DD80(s16);
MotChr *func_001D51C8(s16);
MotChr *func_0020D248(s16);
MotChr *func_001CEE38(s16);
void func_001E7620(MotModel *, s32);
void Node2SetFlagsMove(MotModel *, s32, s32);
f32 func_001E7798(MotModel *);
void func_001E7630(MotModel *, f32);

void OccMotionTimedForwardStart(OccEntry *obj) {
    OccMotionTimed *a = (OccMotionTimed *)((u8 *)(obj) + 0x20);
    MotModel *m;
    MotChr *o;

    switch (a->target) {
    case 0:
        m = func_0020DD80(a->id);
        if (m == 0) {
            OccEnd(obj);
            return;
        }
        break;
    case 1:
        o = func_001D51C8(a->id);
        if (o == 0) {
            OccEnd(obj);
            return;
        }
        m = o->model;
        o->flags |= 0x40;
        break;
    case 2:
    case 3:
        if (a->target == 2) {
            o = func_0020D248(a->id);
        } else {
            o = func_001CEE38(a->id);
        }
        if (o == 0) {
            OccEnd(obj);
            return;
        }
        m = o->model2;
        o->flags |= 0x40;
        break;
    default:
        OccEnd(obj);
        return;
    }
    {
        s32 n;
        if (a->unk4 > 0) {
            n = (s16)(a->mot | 0x80);
        } else {
            n = a->mot;
        }
        func_001E7620(m, n);
    }
    Node2SetFlagsMove(m, 0xC00, 1);
    Node2SetFlagsMove(m, 0x1000, 0);
    a->length = func_001E7798(m);
    a->frame.i = 0;
    func_001E7630(m, a->frame.f);
    a->model = (s32)m;
    a->turnStep = a->turn / a->length;
    if (obj->flags & 0x200) {
        if (a->speed >= 0.099) {
            m->speed = a->speed;
        }
        a->turnStep *= m->speed;
    }
    a->turnStep *= m->speed;
    obj->timer = 1;
}
