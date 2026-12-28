#include "common.h"
#include "field_occ.h"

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
void OccChrFlagForward(struct OccEntry *);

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
typedef struct Chr {
    u8 pad0[8];
    u16 flags;
    u16 actFlags;
    u8 *model;
    u8 pad10[8];
    f32 vel[3];
} Chr;

typedef struct ChrEnemy {
    u8 pad0[8];
    u16 flags;
    u16 actFlags;
    u8 padC[0x18];
    u8 *model;
} ChrEnemy;

Chr *ChrTenantGet(s16);
ChrEnemy *func_0020D248(s16);
void ChrTenantAiSetMode(Chr *, s32);
void func_001FB0E8(Chr *);
void func_001D56C0(Chr *);
void OccChrFlagForward(OccEntry *o) {
    OccChrFlag *s = (OccChrFlag *)((u8 *)(o) + 0x20);

    switch (((OccChrFlag *)((u8 *)(o) + 0x20))->target) {
    case 0: {
        Chr *e = ChrTenantGet(s->id);
        if (e == 0) {
            break;
        }
        switch (s->op) {
        case 0:
            func_001FB0E8(e);
            NO_TAIL_CALL();
            break;
        case 1:
            ChrTenantAiSetMode(e, s->aiMode);
            NO_TAIL_CALL();
            break;
        case 2:
            if (s->clear == 0) {
                e->flags |= 0x20;
            } else {
                e->flags &= ~0x20;
            }
            break;
        case 3:
            if (s->clear == 0) {
                e->flags |= 0x8;
            } else {
                e->flags &= ~0x8;
            }
            break;
        case 4:
            if (s->clear == 0) {
                e->flags |= 0x4;
            } else {
                e->flags &= ~0x4;
            }
            break;
        case 5:
            if (s->clear == 0) {
                e->flags |= 0x400;
            } else {
                e->flags &= ~0x400;
            }
            break;
        case 6:
            if (s->clear == 0) {
                e->flags |= 0x800;
            } else {
                e->flags &= ~0x800;
            }
            break;
        case 7:
            if (s->clear == 0) {
                e->flags |= 0x200;
            } else {
                e->flags &= ~0x200;
            }
            break;
        case 8:
            if (s->clear == 0) {
                e->flags &= ~0x1002;
            } else {
                e->flags |= 0x1002;
            }
            break;
        case 9:
            if (s->clear == 0) {
                *(u16 *)(e->model + 0x32) &= ~2;
            } else {
                *(u16 *)(e->model + 0x32) |= 2;
            }
            break;
        case 10:
            if (s->clear == 0) {
                e->actFlags |= 1;
            } else {
                e->vel[2] = 0;
                e->vel[0] = 0;
                e->vel[1] = 0;
                e->actFlags &= ~1;
            }
            break;
        case 11:
            if (s->clear == 0) {
                e->actFlags &= ~2;
            } else {
                e->actFlags |= 2;
            }
            break;
        case 12:
            func_001D56C0(e);
            NO_TAIL_CALL();
            break;
        case 13:
            if (s->clear == 0) {
                e->flags |= 0x80;
            } else {
                e->flags &= ~0x80;
            }
            break;
        }
        break;
    }
    case 1: {
        ChrEnemy *f = func_0020D248(s->id);
        if (f == 0) {
            break;
        }
        switch (s->op) {
        case 0:
            break;
        case 3:
            if (s->clear == 0) {
                f->flags |= 0x8;
            } else {
                f->flags &= ~0x8;
            }
            break;
        case 4:
            if (s->clear == 0) {
                f->flags |= 0x4;
            } else {
                f->flags &= ~0x4;
            }
            break;
        case 5:
            if (s->clear == 0) {
                f->flags |= 0x400;
            } else {
                f->flags &= ~0x400;
            }
            break;
        case 6:
            if (s->clear == 0) {
                f->flags |= 0x800;
            } else {
                f->flags &= ~0x800;
            }
            break;
        case 9:
            if (s->clear == 0) {
                *(u16 *)(f->model + 0x32) &= ~2;
            } else {
                *(u16 *)(f->model + 0x32) |= 2;
            }
            break;
        case 13:
            if (s->clear == 0) {
                f->flags |= 0x80;
            } else {
                f->flags &= ~0x80;
            }
            break;
        }
        break;
    }
    }
}
