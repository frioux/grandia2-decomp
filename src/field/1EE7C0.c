#include "common.h"
#include "field_occ.h"

struct GphGaObject;
struct GphModel;
struct GphMotion;
struct GphPart;
struct GphModel;
struct GphPart;
struct OccCond;
struct OccEntry;
struct GphModel *func_0020DD80(s32);
void OccEnd(struct OccEntry *);
void OccObjParamForwardStart(struct OccEntry *);

typedef f32 FVECTOR[4] __attribute__((aligned(16)));
typedef s32 IVECTOR[4] __attribute__((aligned(16)));
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

typedef struct OccSound {
    f32 pos[3];
    u8 padC[4];
    s16 se;
    s16 unk12;
    u16 mode;
} OccSound;

typedef struct OccChrMove {
    f32 pos[3];
    u8 padC[4];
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
    u8 padC[4];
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
    u8 padC[4];
    s32 unk10;
    s32 unk14;
    s32 unk18;
    f32 unk1C;
    f32 fov;
    u8 unk24;
} OccCameraSetPos;

typedef union OccParams {
    u8 raw[0x60];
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
struct GphModel;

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
void OccObjParamForwardStart(OccEntry *o) {
    OccObjParam *s = (( OccObjParam *)((u8 *)(o) + 0x20));
    GphModel *e;

    switch (s->type) {
    case 0:
        switch (s->op) {
        case 1:
            e = func_0020DD80((( OccObjParam *)((u8 *)(o) + 0x20))->id);
            if (e == ((void *)0)) {
                OccEnd(o);
                return;
            }
            s->saved = *(f32 *)((u8 *)e + 0x60);
            *(f32 *)((u8 *)e + 0x60) = s->value;
            o->timer = s->time;
            break;
        case 0:
        case 2:
        case 3:
            o->timer = 1;
            break;
        }
        break;
    case 1:
    case 2:
        o->timer = 1;
        break;
    }
}
