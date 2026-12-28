#include "common.h"
#include "field_occ.h"

typedef struct GphPart {
    s32 unk0;
    u32 flags;
    s32 unk8;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
} GphPart;
typedef struct GphModel {
    s32 unk0;
    u32 flags;
    f32 pos[3];
    s32 rot[3];
    f32 scale[3];
    u16 partCount;
} GphModel;
struct GphPart *func_00216C98(struct GphModel *, s32);
struct OccCond;
struct OccEntry;
struct GphModel *func_0020DD80(s32);
void OccEnd(struct OccEntry *);
void OccPartFlipStart(struct OccEntry *);
typedef f32 FVECTOR[3];
typedef s32 IVECTOR[3];
typedef f32 FMATRIX[4][4];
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

void OccPartFlipStart(OccEntry *o) {
    OccPartFlip *s = (OccPartFlip *) (((u8 *) o) + 0x20);
    s32 i;
    GphPart *n;
    do {
        s->model = func_0020DD80(((OccPartFlip *) (((u8 *) o) + 0x20))->id);
    }
    while (0);
    if (s->model == 0) {
        OccEnd(o);
        return;
    }
    s->wait = s->period + 1;
    if (o->state == 4) {
        o->timer = (s->last - s->first) + 1;
        s->cur = s->first;
    } else {
        o->timer = (s->last - s->first) - 1;
        s->cur = s->last - 1;
    }
    i = s->first;
    for (;;) {
        if (i > s->last) {
            return;
        }
        n = func_00216C98(s->model, i);
        if (n == ((void *) 0)) {
            break;
        }
        if (s->cur != i) {
            n->flags |= 8;
        } else {
            n->flags &= ~8;
        }
        i++;
    }
    ((s32 (*)(OccEntry *)) OccEnd)(o);
}
