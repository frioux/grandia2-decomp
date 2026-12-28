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

typedef struct OccCondTerm {
    s16 type;
    s16 id;
    s16 value;
} OccCondTerm;

typedef struct OccCond {
    u16 op;
    OccCondTerm terms[2];
} OccCond;

typedef struct OccMapJump {
    s16 map;
    s16 entrance;
    s16 fade;
    s16 fadeTime;
    s16 walkDir;
    u16 unkA;
    f32 x;
    f32 z;
    s8 unk14;
    s8 unk15;
    s16 wait;
    s16 frame;
} OccMapJump;

typedef struct OccTween {
    s16 target;
    s16 ease;
    s16 id;
    s16 part;
    s16 last;
    s16 time;
    union {
        f32 f[3];
        s32 i[3];
    } to;
    u16 interval;
    s16 save;
    f32 accel;
    s16 seForward;
    s16 seBackward;
    f32 from[3];
    union {
        f32 f[3];
        s32 i[3];
    } delta;
    s16 count;
} OccTween;

typedef struct OccSwitch {
    s16 target;
    s16 mode;
    s16 id;
    s16 part;
    s16 last;
    u16 time;
    s16 interval;
    s16 ramp;
    s16 unk10;
    s16 cur;
    s16 wait;
} OccSwitch;

typedef struct OccMotion {
    s16 target;
    s16 id;
    s16 unk4;
    s16 mot;
    s16 loops;
    s16 blend;
    f32 length;
    s32 model;
    f32 frame;
    s16 loop;
} OccMotion;

typedef struct OccMotionCtrl {
    s16 skip;
    s16 target;
    s16 id;
    s16 op;
    f32 value;
    s16 unkC;
} OccMotionCtrl;

typedef struct OccPartFlip {
    s16 id;
    s16 first;
    s16 last;
    s16 period;
    s32 model;
    s16 wait;
    s16 cur;
} OccPartFlip;

typedef struct OccPath {
    s16 path;
    s16 target;
    s16 id;
    s16 big;
    s16 slot;
    s16 frame;
    s16 wait;
} OccPath;

typedef struct OccPartPair {
    s16 id;
    s16 part[2];
    s16 mode;
    union {
        s32 i[3];
        f32 f[3];
    } step;
    u16 lag;
    s16 count;
    u16 delay;
    s16 se;
    u8 pad1C[0x18];
    s16 done[2];
    s16 wait[2];
} OccPartPair;

typedef struct OccTrap {
    s16 damage;
    s16 knock;
    s16 dir;
    s16 size;
    f32 unk8;
    f32 scale;
    u16 hit;
    u16 stun;
} OccTrap;

typedef struct OccCamScript {
    s16 mode;
    s16 script;
} OccCamScript;

typedef struct OccShake {
    u8 id;
    u8 part;
    u8 delay[3];
    u8 decayMode;
    u8 pad6[2];
    s32 amp[3];
    s32 accel;
    s32 base[3];
    s32 decay;
    u8 pad28[2];
    u8 wait[3];
    s8 dir[3];
    s32 speed[3];
    s32 rot[3];
    s32 swing[3];
} OccShake;

typedef struct OccSound {
    f32 pos[3];
    
    s16 se;
    s16 unk12;
    u16 mode;
} OccSound;

typedef struct OccObjParam {
    s16 id;
    s16 part;
    s16 last;
    s16 type;
    s16 op;
    u8 padA[2];
    f32 value;
    u16 time;
    s16 slot;
    s16 unk14;
    u8 pad16[2];
    f32 saved;
} OccObjParam;

typedef struct OccChrFlag {
    s16 target;
    s16 id;
    s16 op;
    s16 clear;
    u16 aiMode;
} OccChrFlag;

typedef struct OccLadder {
    f32 end0[3];
    f32 end1[3];
    f32 unk18;
} OccLadder;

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

typedef struct OccFogFade {
    u8 rgb[3];
    u8 pad3;
    s16 color[3];
    s16 time;
    s16 unkC;
    u8 padE[2];
    f32 to[4];
    f32 colorDelta[3];
    f32 delta[4];
    f32 from[4];
    s16 colorFrom[3];
    s16 count;
    s16 mode;
} OccFogFade;

typedef struct OccMisc {
    s16 unk0;
    s16 unk2;
    u32 op;
    u32 unk8;
    s32 unkC;
    u8 pad10[4];
    s32 unk14;
    s32 unk18;
    s16 wait;
} OccMisc;

typedef struct OccUvScroll {
    s16 unk0;
    s16 ease;
    s16 id;
    s16 part;
    s16 last;
    s16 time;
    s32 u;
    s32 v;
} OccUvScroll;

typedef struct OccStateSet {
    s16 op;
    s16 value;
    s16 unk4;
    u8 unk6;
    u8 pad7;
    u16 type;
    s16 id;
} OccStateSet;

typedef struct OccMovie {
    u8 movie;
} OccMovie;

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

typedef struct OccPartCollapse {
    u8 id;
    u8 first;
    u8 last;
    u8 ease;
    u8 expand;
    u8 time;
    u8 backTime;
    u8 jitter[3];
    u8 padA;
    u8 frame;
    s16 pos[12][3];
} OccPartCollapse;

typedef struct OccWipe {
    s16 param1;
    s8 type;
    u8 pad3;
    s8 param0;
} OccWipe;

typedef struct OccMotionTimed {
    s16 target;
    s16 id;
    s16 unk4;
    s16 mot;
    s16 nextMot;
    s16 turn;
    s16 turnEnd;
    s8 blend;
    s8 rootMove;
    f32 speed;
    f32 unk14;
    s32 model;
    f32 turnStep;
    f32 length;
    union {
        s32 i;
        f32 f;
    } frame;
} OccMotionTimed;

typedef struct OccChrFlags {
    s16 target;
    s16 id;
    s8 op[11];
} OccChrFlags;

typedef struct OccLensFlare {
    s16 enable;
    s16 x;
    s16 y;
    s16 z;
} OccLensFlare;

typedef struct OccScreenFx {
    u8 effect;
    u8 noHold;
    s16 time;
    s16 unk4;
    u8 pad6[2];
    f32 unk8;
    f32 unkC;
} OccScreenFx;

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

typedef struct OccMapReload {
    u8 unk0;
    u8 unk1;
} OccMapReload;

typedef struct OccVibrate {
    u16 time;
    u8 motor;
    u8 level;
} OccVibrate;

typedef struct OccChrFace {
    u8 target;
    u8 noBlink;
    u16 id;
    u8 face;
} OccChrFace;

typedef struct OccChrTurn {
    u8 toChr;
    u8 target;
    u8 otherTarget;
    u8 mode;
    u16 id;
    u16 otherId;
    f32 speed;
    f32 angle;
    u8 unk10;
} OccChrTurn;

typedef struct OccChrLook {
    u8 toChr;
    u8 target;
    u8 otherTarget;
    u8 mode;
    u16 id;
    u16 otherId;
    f32 speed;
    f32 unkC;
    f32 angle;
} OccChrLook;

typedef struct OccParticle {
    u16 effect;
    u8 pad2[2];
    s32 start;
    u8 pad8[8];
    f32 pos[4];
    f32 rot[4];
} OccParticle;

typedef struct OccQuake {
    u16 mode;
    u8 pad2[2];
    f32 strength;
    s32 time;
} OccQuake;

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
