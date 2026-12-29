#include "common.h"
#include "field_occ.h"
#include "field_gph.h"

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

struct VuVec3;
struct GphPart *ChrModelFindPart(struct GphModel *, s32);
struct OccCond;
struct OccEntry;
struct VuVec3;
struct GphModel *FldObjGet(s32);
void OccEnd(struct OccEntry *);
void OccPartCollapseForwardStart(s16 *);

typedef f32 FVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

typedef struct VuVec3 {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;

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

void ChrObjGetPositionOccOp(GphPart *, VuVec3 *);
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
