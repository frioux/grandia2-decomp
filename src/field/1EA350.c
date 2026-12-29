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

struct EvtArea;
struct OccCond;
struct OccEntry;

typedef f32 FVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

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
    void *link;
    u16 start;
    s16 count;
    f32 pos[3];
    f32 move[3];
    f32 ofs[3];
    s32 rot[3];
    f32 scale[3];
    f32 radius;
    union {
        f32 box[7];
        struct {
            f32 a[3];
            f32 b[3];
        } capsule;
        struct {
            f32 ofs[3];
            f32 radius;
            f32 height;
        } cylinder;
    } shapeData;
} EvtArea;

typedef struct Fog {
    u8 pad0[0xC];
    f32 unkC;
} Fog;

void OccEnd(OccEntry *);
GphModel *FldObjGet(s16);
GphPart *ChrModelFindPart(GphModel *, s32);
EvtArea *EvtAreaGet(s16);
Fog *FldBgFindById(s16);
void ChrObjGetScaleOccOp(GphPart *, f32 *);
void ObjGetScaleOccOp(GphModel *, f32 *);

void OccScaleForwardStart(OccEntry *obj) {
    OccTween *s = (OccTween *)((u8 *)(obj) + 0x20);
    GphModel *e;
    GphPart *e2;
    EvtArea *e3;
    Fog *e4;

    obj->timer = s->time;
    switch (s->ease) {
    case 0:
        s->delta.f[0] = s->to.f[0];
        s->delta.f[1] = s->to.f[1];
        s->delta.f[2] = s->to.f[2];
        s->count = s->interval;
        break;
    case 1:
    case 2:
    case 3:
    case 4:
        switch (((OccTween *)((u8 *)(obj) + 0x20))->target) {
        case 0:
            e = FldObjGet(s->id);
            if (e == 0) {
                OccEnd(obj);
                return;
            }
            if (obj->flags & 0x100) {
                e2 = ChrModelFindPart(e, s->part);
                if (e2 == 0) {
                    OccEnd(obj);
                    return;
                }
                ChrObjGetScaleOccOp(e2, s->from);
            } else {
                ObjGetScaleOccOp(e, s->from);
            }
            break;
        case 1:
            e3 = EvtAreaGet(s->id);
            if (e3 == 0) {
                OccEnd(obj);
                return;
            }
            s->from[0] = e3->scale[0];
            s->from[1] = e3->scale[1];
            s->from[2] = e3->scale[2];
            break;
        case 2:
            e4 = FldBgFindById(s->id);
            if (e4 == 0) {
                OccEnd(obj);
                return;
            }
            s->from[0] = e4->unkC;
            s->from[1] = 0;
            s->from[2] = 0;
            break;
        }
        s->delta.f[0] = s->to.f[0] - s->from[0];
        s->delta.f[1] = s->to.f[1] - s->from[1];
        s->delta.f[2] = s->to.f[2] - s->from[2];
        s->count = 0;
        break;
    }
}
