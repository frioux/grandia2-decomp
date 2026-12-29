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

typedef struct OccSound {
    f32 pos[3];
    
    s16 se;
    s16 unk12;
    u16 mode;
} OccSound;

typedef struct OccChrMove {
    f32 pos[3];
    
    s16 target;
    s16 id;
    f32 speed;
    s16 yaw;
    s16 mode;
    s16 time;
    s16 area;
    f32 vel[3];
} OccChrMove;

typedef struct OccMapEffect {
    f32 pos[3];
    
    u8 unk10;
    u8 pad11;
    u8 effect;
    u8 pad13;
    s16 id;
    s16 part;
    s16 unk18;
    s16 unk1A;
} OccMapEffect;

typedef struct OccCameraSetPos {
    f32 pos[3];
    
    s32 unk10;
    s32 unk14;
    s32 unk18;
    f32 unk1C;
    f32 fov;
    u8 unk24;
} OccCameraSetPos;

typedef union OccParams {
    u8 raw[0x58];
    OccMapJump mapJump;
    OccTween tween;
    OccSwitch sw;
    OccMotion motion;
    OccMotionCtrl motionCtrl;
    OccPartFlip partFlip;
    OccPath path;
    OccPartPair partPair;
    OccTrap trap;
    OccCamScript camScript;
    OccShake shake;
    OccSound sound;
    OccObjParam objParam;
    OccChrFlag chrFlag;
    OccLadder ladder;
    OccChrMove chrMove;
    OccFogFade fogFade;
    OccMisc misc;
    OccUvScroll uvScroll;
    OccStateSet stateSet;
    OccMovie movie;
    OccAlphaPulse alphaPulse;
    OccPartCollapse partCollapse;
    OccWipe wipe;
    OccMotionTimed motionTimed;
    OccChrFlags chrFlags;
    OccLensFlare lensFlare;
    OccScreenFx screenFx;
    OccMapEffect mapEffect;
    OccCameraSetPos cameraSetPos;
    OccMapReload mapReload;
    OccVibrate vibrate;
    OccChrFace chrFace;
    OccChrTurn chrTurn;
    OccChrLook chrLook;
    OccParticle particle;
    OccQuake quake;
} OccParams;

typedef struct OccEntry {
    s16 timer;
    s16 state;
    s16 id;
    s16 unk6;
    OccCond cond;
    u16 flags;
    s16 kind;
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
    OccParams params;
} OccEntry;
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
MotModel *FldObjGet(s16);
MotChr *ChrTenantGet(s16);
MotChr *PartyGetMemberById(s16);
MotChr *PartyMemberGet(s16);
void ChrObjSetMotionNumberOccOp(MotModel *, s32);
void ChrObjSetFlagsOccOp(MotModel *, s32, s32);
f32 ChrMotGetLastFrame(MotModel *);
void ChrObjSetMotionFrameOccOp(MotModel *, f32);

void OccMotionTimedForwardStart(OccEntry *obj) {
    OccMotionTimed *a = (OccMotionTimed *)((u8 *)(obj) + 0x20);
    MotModel *m;
    MotChr *o;

    switch (a->target) {
    case 0:
        m = FldObjGet(a->id);
        if (m == 0) {
            OccEnd(obj);
            return;
        }
        break;
    case 1:
        o = ChrTenantGet(a->id);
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
            o = PartyGetMemberById(a->id);
        } else {
            o = PartyMemberGet(a->id);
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
        ChrObjSetMotionNumberOccOp(m, n);
    }
    ChrObjSetFlagsOccOp(m, 0xC00, 1);
    ChrObjSetFlagsOccOp(m, 0x1000, 0);
    a->length = ChrMotGetLastFrame(m);
    a->frame.i = 0;
    ChrObjSetMotionFrameOccOp(m, a->frame.f);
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
