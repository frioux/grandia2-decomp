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
struct GphLight;
struct VuVec3;
struct ChrEnemyWork;
struct ChrMotTable;
struct ChrObj;
struct ChrTenantArea;
struct ChrTenantTrack;
struct ChrTrail;
struct EvtArea;
struct FldCharDef;
struct FldEncGroup;
struct FldHpGauge;
struct FldLightRec;
struct FldMoveCmd;
struct OccCond;
struct OccEntry;
struct VuVec3;
struct EvtArea *EvtAreaGet(s32);
void EvtAreaSetPos(struct EvtArea *, f32 *);
s32 FldCalcYaw(f32 *, f32 *);
struct GphModel *func_0020DD80(s32);
void OccPathForward(struct OccEntry *);

typedef f32 FVECTOR[3];
typedef s32 IVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

typedef struct VuVec3 {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;

typedef struct GphLight {
    s16 unk0;
    s16 unk2;
    s32 id;
    s32 type;
    s32 enable;
    FVECTOR dir;
    FVECTOR color;
    f32 range;
    f32 intensity;
} GphLight;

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

typedef struct EvtArea {
    s16 unk0;
    s16 id;
    s8 state;
    s8 target;
    s8 shape;
    u8 flags;
    s8 mode;
    u8 chk;
    s8 unkA;
    s8 result;
    struct GphModel *link;
    u16 start;
    s16 count;
    u8 pad14[0xC];
    FVECTOR pos;
    FVECTOR move;
    FVECTOR ofs;
    f32 scale[3];
    f32 unk5C;
    s32 rot[3];
    f32 radius;
    u8 pad70[0x10];
    FVECTOR mtx[4];
    union {
        f32 box[12];
        struct {
            FVECTOR a;
            FVECTOR b;
        } capsule;
        struct {
            FVECTOR ofs;
            f32 radius;
            f32 height;
        } cylinder;
    } shapeData;
    u8 padF0[0x10];
} EvtArea;

typedef struct FldPath {
    s16 id;
    s16 nodeStart;
    s16 nodeCount;
    s16 eventStart;
    s16 eventCount;
    u8 padA[2];
} FldPath;

typedef struct FldPathEvent {
    s16 frame;
    u8 type;
    u8 pad3;
    s16 arg;
    u8 pad6[2];
} FldPathEvent;

typedef struct ChrTenantOp {
    s16 op;
    s16 arg1;
    s16 arg2;
} ChrTenantOp;

typedef struct ChrTenantTrack {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    ChrTenantOp ops[32];
} ChrTenantTrack;

typedef struct ChrTenantArea {
    u16 id;
    u8 kind;
    u8 pointCount;
    f32 x0;
    f32 z0;
    f32 x1;
    f32 z1;
    VuVec3 centre;
    VuVec3 points[6];
} ChrTenantArea;

typedef struct ChrTrail {
    FVECTOR pos[60];
    s32 tag[60];
    s32 head;
} ChrTrail;

typedef struct MapPathSmall {
    f32 x[64];
    f32 y[64];
    f32 z[64];
} MapPathSmall;

typedef struct MapPathBig {
    f32 x[0x220];
    f32 y[0x220];
    f32 z[0x220];
} MapPathBig;

typedef struct MapPathWork {
    f32 x[20];
    f32 y[20];
    f32 z[20];
    f32 e[20];
    f32 c[20];
    f32 px[0x220];
    f32 py[0x220];
    f32 pz[0x220];
    MapPathSmall small[8];
    MapPathBig big[8];
    s16 smallUsed[8];
    s16 bigUsed[8];
} MapPathWork;
typedef struct PathSmall {
    f32 x[64];
    f32 y[64];
    f32 z[64];
} PathSmall;

typedef struct PathBig {
    f32 x[544];
    f32 y[544];
    f32 z[544];
} PathBig;

typedef struct PathWork {
    u8 pad0[0x1B10];
    PathSmall small[8];
    PathBig big[8];
    s16 smallUsed[8];
    s16 bigUsed[8];
} PathWork;

typedef struct PathEvent {
    s16 frame;
    u8 type;
    u8 pad3;
    s16 arg;
    s16 unk6;
} PathEvent;

typedef struct PathHead {
    u8 pad0[6];
    s16 eventStart;
    s16 eventCount;
    s16 unkA;
} PathHead;

extern PathWork *mapPathWork;
extern PathHead *fldPathTable;
extern PathEvent *D_00239544;

void func_001E6700(GphModel *, f32 *);
void *func_001E1B18(s16);
void func_001E7850(void *, f32 *);
void *FldPointLightGet(s16);
void func_001E79D0(void *, f32 *);
void *ChrTenantGet(s16);
void *func_0020D248(s16);
void *func_001CEE38(s16);
void FldObjMoveTo(void *, f32 *, s32, f32);
void func_001F78D0(void *, f32 *, s32, f32);
void OccWake(s16);
void OccsWake(s16);

void OccPathForward(OccEntry *o) {
    OccPath *s = (OccPath *)((u8 *)(o) + 0x20);
    f32 v[3];
    void *t;
    GphModel *c;
    PathHead *q;
    PathEvent *ev;
    PathEvent *base;
    s32 i;

    if (s->big == 0) {
        v[0] = mapPathWork->small[s->slot].x[s->frame];
        v[1] = mapPathWork->small[s->slot].y[s->frame];
        v[2] = mapPathWork->small[s->slot].z[s->frame];
    } else {
        v[0] = mapPathWork->big[s->slot].x[s->frame];
        v[1] = mapPathWork->big[s->slot].y[s->frame];
        v[2] = mapPathWork->big[s->slot].z[s->frame];
    }
    switch (s->target) {
    case 0: {
        GphModel *m = func_0020DD80(s->id);
        if (m != 0) {
            func_001E6700(m, v);
        }
        break;
    }
    case 1: {
        void *m = func_001E1B18(s->id);
        if (m != 0) {
            func_001E7850(m, v);
        }
        break;
    }
    case 2:
        break;
    case 3: {
        void *m = FldPointLightGet(s->id);
        if (m != 0) {
            func_001E79D0(m, v);
        }
        break;
    }
    case 4:
        t = ChrTenantGet(s->id);
        if (t != 0 && (c = *(GphModel **)((u8 *)t + 0xC)) != 0) {
            if (o->flags & 0x800) {
                c->pos[0] = v[0];
                c->pos[1] = v[1];
                c->pos[2] = v[2];
            } else {
                FldObjMoveTo(t, v, 0, 8000.0f);
            }
        }
        break;
    case 5:
    case 6:
        if (s->target == 5) {
            t = func_0020D248(s->id);
        } else if (s->target == 6) {
            t = func_001CEE38(s->id);
        } else {
            return;
        }
        if (t != 0 && (c = *(GphModel **)((u8 *)t + 0x24)) != 0) {
            if (o->flags & 0x800) {
                c->pos[0] = v[0];
                c->pos[1] = v[1];
                c->pos[2] = v[2];
            } else {
                func_001F78D0(t, v, 0, 8000.0f);
            }
        }
        break;
    }
    q = &fldPathTable[s->path];
    if (q->eventCount > 0) {
        base = &D_00239544[q->eventStart];
        for (i = 0; i < q->eventCount; i++) {
            ev = &base[i];
            if (ev->frame == s->frame) {
                switch (ev->type) {
                case 0:
                    if (ev->arg >= s->wait) {
                        s->frame--;
                        s->wait++;
                        o->timer++;
                    } else {
                        s->wait = 0;
                    }
                    break;
                case 1:
                    OccWake(ev->arg);
                    break;
                case 2:
                    OccsWake(ev->arg);
                    break;
                }
                break;
            }
        }
    }
    s->frame++;
    if (o->timer == 0) {
        if (s->big == 0) {
            mapPathWork->smallUsed[s->slot] = 0;
        } else {
            mapPathWork->bigUsed[s->slot] = 0;
        }
    }
}
