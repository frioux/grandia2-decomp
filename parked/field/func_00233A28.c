/* score 280 */
#include "common.h"

struct ChrFaceAnim;
struct ChrModelData;
struct ChrPack;
struct ChrPackBinding;
struct GphGaObject;
struct GphModel;
struct GphMotion;
struct GphPart;
struct PtyUnit;
struct VuVec3;
struct BtlAction;
struct BtlActionSet;
struct BtlCharDef;
struct BtlUnit;
struct ChrModelData;
struct GphModel;
struct GphMotion;
struct GphPart;
struct PtyMoveLevelData;
struct VuVec3;
s32 BtlUnitCollectAreaTargets(struct BtlUnit *, struct VuVec3 *);
void func_00233A28(struct BtlUnit *);

typedef f32 FVECTOR[4] __attribute__((aligned(16)));
typedef s32 IVECTOR[4] __attribute__((aligned(16)));
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

typedef struct VuVec3 {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;

typedef struct GphMotion {
    s32 unk0;
    u16 frameCount;
    u8 pad6[2];
    u16 flags;
    u16 unkA;
    u16 partCount;
    u16 playFlags;
} GphMotion;

typedef struct GphMotSlot {
    GphMotion *motion;
    f32 frame;
} GphMotSlot;

typedef struct GphGaObject {
    u8 mode;
    u8 flags;
    u8 clip;
    u8 unk3;
    u8 pad4[4];
    s32 texId;
    u8 *vtxPkt;
    FVECTOR center;
    f32 radius;
    void *deformBuf0;
    f32 unk28;
    void *deformBuf1;
    f32 unk30;
    void *envUv;
    f32 *ambient;
    s32 lightBlock;
    s32 unk40;
    s32 triCount;
    s32 vtxCount;
    u16 *skin;
    void *indices;
    s32 gsPkt;
    s32 mtx;
    void *mtx2;
    FVECTOR *verts;
    void *normals;
    void *uvs;
    void *colors;
    f32 unk70;
    f32 unk74;
    f32 uOffset;
    f32 vOffset;
} GphGaObject;

typedef struct GphPart {
    s32 unk0;
    s32 id;
    u16 flags;
    u8 unkA;
    u8 motionSlot;
    f32 *mtx;
    FVECTOR pos;
    IVECTOR rot;
    FVECTOR scale;
    GphGaObject *gaObjs;
    GphGaObject *gaObjsCopy;
    u16 child;
    u16 next;
    u16 groupPartCount;
    u8 pad4E[2];
    u8 drawFlags;
    u8 drawn;
    u16 unk52;
    u16 attr;
    u16 gsFlags;
    u8 alphaFix;
    u8 unk59;
    u8 unk5A;
    u8 prio;
    u8 effect;
    u8 pad5D;
    u16 gaObjCount;
    s16 uvScroll[4];
    s32 gsPkt;
    void *skinBuf;
    FVECTOR color;
    FVECTOR ambient;
    FVECTOR cullSphere;
} GphPart;

typedef struct GphModel {
    s32 unk0;
    s32 objId;
    u16 flags;
    s8 cull;
    u8 unkB;
    f32 *mtx;
    FVECTOR pos;
    IVECTOR rot;
    FVECTOR scale;
    u16 partCount;
    u8 pad42[2];
    GphPart *parts;
    f32 *restMtx;
    FMATRIX *viewMtx;
    f32 cullScale;
    u32 pktSize;
    GphGaObject *gaObjs;
    u16 gaObjCount;
    u8 pad5E[2];
    FVECTOR cullSphere;
    s32 motionMode;
    f32 blend;
    u8 pad78[8];
    GphMotSlot motion[2];
} GphModel;

typedef struct ChrModelData {
    s32 partCount;
    s32 gaObjCount;
    u8 pad8[4];
    u16 flags;
    u8 padE[2];
    FVECTOR pos;
    IVECTOR rot;
    FVECTOR scale;
    FVECTOR cullSphere;
    GphPart *parts;
    GphGaObject *gaObjs;
    u8 pad58[4];
    f32 unk5C;
    s32 unk60;
    s32 unk64;
} ChrModelData;

typedef struct ChrPack {
    u8 pad0[0xC];
    s32 modelPac;
    s32 enemyData;
    s32 items[8];
    s32 motions[32];
    s32 motionEvents[32];
    s32 unk134[4];
    s32 modelPacks[8];
    s32 animSets[8];
    s32 chunks[8];
    s32 unk1A4[8];
} ChrPack;

typedef struct ChrFaceIds {
    s32 unk0;
    s32 ids[8];
} ChrFaceIds;

typedef struct ChrPackBinding {
    ChrPack *pack;
    s32 modelPac;
    ChrFaceIds faces;
} ChrPackBinding;

typedef struct ChrFaceAnim {
    u8 face;
    u8 mode;
    u16 blinkStep;
    u16 blinkTimer;
    u16 stepTimer;
    s32 *faces;
} ChrFaceAnim;

struct PtyUnit;
struct PtyTraceDef;
struct PtyMoveLevelData;
struct GphMotion;
struct GphModel;

struct BtlUnit;

typedef struct BtlAction {
    u8 targetCmd;
    s8 targetSide;
    s8 scopeMode;
    s8 scopeType;
    u8 unk4;
    s8 dimKind;
    s16 moveId;
    s32 name;
    u8 padC[2];
    s16 reach;
    struct PtyMoveLevelData *level;
    s16 comboIds[4];
} BtlAction;

typedef struct BtlActionSet {
    s16 type;
    s8 prob[6];
    BtlAction *actions[5];
} BtlActionSet;

typedef struct BtlChrData {
    s16 unk0;
    u8 pad2;
    s8 unk3;
    u8 pad4[2];
    s8 unk6;
    s8 unk7;
    u8 pad8[4];
    s8 expSklKind[2];
    s16 gaugeMax[2];
    s16 gaugeMin[2];
    u8 gaugeDrain;
    u8 pad17;
    s32 gold[2];
    u8 dropRank;
    s8 goldLargeRate;
    s8 itemRate;
    u8 pad23[0x80];
    s8 traceCount;
    struct PtyTraceDef *traces;
    u8 padA8[4];
    BtlActionSet *actionSets;
    u8 padB0;
    u8 actionSetCount;
    u8 padB2[0x2A];
    s8 unkDC;
    u8 summonCount;
    u16 summonId;
} BtlChrData;

typedef struct BtlCharDef {
    s32 id;
    s8 slot;
    s8 type;
    s8 unk6;
    u8 pad7;
    void (*setState)(struct BtlUnit *, s32);
    void (*init)(struct BtlUnit *);
    s32 (*attack)(struct BtlUnit *);
    void (*validate)();
    BtlChrData *data;
    ChrPackBinding *faceData;
    s16 dieParts[2];
    s16 dieParts2[2];
    ChrModelData *modelPack;
    struct GphMotion *motions[12];
    s16 *motionEvents[12];
} BtlCharDef;

typedef struct BtlUnit {
    s32 id;

    struct GphMotion *motion;
    f32 motionLast;
    s16 *evtCur;
    s16 *evtStart;
    s16 *evtLoop;
    f32 frame;
    f32 frameSpeed;
    f32 loopStart;
    f32 loopEnd;
    s16 loopCount;
    s8 motionNo;
    u8 headLook;
    s8 wake;
    s8 unk2D;
    u8 pad2E[2];
    s32 evtIds[5];
    s16 *evtArgs[4];
    ChrFaceAnim face;

    s32 state;
    s32 stateCount;
    s32 phase;
    s32 subPhase;
    s32 target;
    s32 attacker;
    s32 flags;
    f32 knockback;
    s32 run;

    s32 combo;
    s32 action;
    s32 scopeType;
    f32 scopeRadius;
    void *mgcProg;
    s32 skillId;
    s8 skillLevel;
    s8 ai;
    s8 eggMagic[6];
    s16 eggNo[6];
    s32 turn;
    s32 flag;
    s8 comboLeader;
    s8 comboPartners[3];
    u8 padBC[4];

    FVECTOR pos;
    FVECTOR unkD0;
    FVECTOR moveTarget;
    s32 rot[3];
    s32 turnLeft;
    FVECTOR scale;
    FVECTOR ambient;
    f32 alpha;
    f32 alphaStep;
    f32 unk128;
    f32 unk12C;
    f32 dust;
    s32 rotVel;
    s32 rotAccel;
    s32 rotVelMax;

    s32 ipMode;
    f32 ipPos;
    f32 ipSpeed;
    f32 ipDamage;
    f32 ipRate;
    s32 ipStop;
    f32 ipRet;
    s32 retState;
    s32 retPhase;
    void (*stateHandler)(struct BtlUnit *);
    void (*hookPre)(struct BtlUnit *);
    void (*hookPost)(struct BtlUnit *);
    void (*hookDraw)(struct BtlUnit *);
    void (*partHooks[3])(struct BtlUnit *);
    u8 pad180[8];
    s32 unk188;
    s32 unk18C;

    s16 exeSp;
    s16 exeGood;
    s16 exeBad;
    s16 transp;
    s16 antiMagic;
    s16 regene;
    s16 sleep;
    s16 confu;
    s16 sealS;
    s16 sealM;
    s16 bind;
    s16 vanish;
    s16 statMod[5];
    u16 powUp;
    s32 wall;
    s32 mvp;
    s16 exp;
    s16 item;
    f32 itemRate;
    s8 treasure;
    s8 unk1C5;
    s8 parts[3];
    s8 body;
    u8 pad1CA[2];
    s32 partsChr;
    s32 rtAct;
    s32 rtP;
    f32 unk1D8;
    u8 pad1DC[8];
    f32 unk1E4;
    u8 pad1E8[4];
    BtlCharDef *def;
    struct PtyUnit *params;
    struct GphModel *model;
    u8 pad1F8[8];
} BtlUnit;
extern u8 D_00240200[];

typedef struct { u8 pad[0x200]; } UnitStride;
void func_00233A28(BtlUnit *arg0) {
    UnitStride *u = (UnitStride *)D_00240200;
    s32 i = arg0->target;

    do {
        BtlUnitCollectAreaTargets(arg0, (VuVec3 *)&u[i]);
    } while (0);
}
