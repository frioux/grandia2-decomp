#include "common.h"
#include "field_occ.h"

// score 10 from src/field/5BC370.c:OccShakeForward ratio 1.0
// syms FldObjGet=20DD80 ChrModelFindPart=216C98

struct GphModel;
struct GphPart;
struct GphPart *ChrModelFindPart(struct GphModel *, s32);
struct GphModel;
struct GphPart;
struct OccCond;
struct OccEntry;
struct GphModel *FldObjGet(s32);
void OccShakeForward(struct OccEntry *);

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
struct GphPart {
    u8 pad0[0x18];
    s32 rot[3];
};

struct GphModel {
    u8 pad0[0x14];
    s32 rot[3];
};

typedef struct GphPart GphPart;
typedef struct GphModel GphModel;

void OccShakeForward(OccEntry *o) {
    OccShake *s = (( OccShake *)((u8 *)(o) + 0x20));
    GphModel *e;
    GphPart *n;
    s32 i;
    s32 t;
    s32 d;
    s32 r;

    e = FldObjGet((( OccShake *)((u8 *)(o) + 0x20))->id);
    if (s->part != 0) {
        n = ChrModelFindPart(e, s->part);
    } else {
        n = ((void *)0);
    }
    for (i = 0; i < 3; i++) {
        if (s->wait[i] != 0) {
            s->wait[i]--;
            continue;
        }
        if (s->dir[i] == 0) {
            continue;
        }
        t = s->rot[i] + s->speed[i];
        s->rot[i] = t;
        if (n != ((void *)0)) {
            n->rot[i] = t;
        } else {
            e->rot[i] = t;
        }
        if (s->dir[i] > 0) {
            t = s->speed[i];
            r = t - s->accel;
            if (r <= 0 && t > 0) {
                s->speed[i] = -t;
            } else {
                s->speed[i] = r;
            }
            if (s->base[i] < s->rot[i]) {
                continue;
            }
            d = s->swing[i] - s->decay;
            s->swing[i] = d;
            if (s->decay < d) {
                s->speed[i] = -d;
                s->dir[i] = -1;
            } else {
                s->dir[i] = 0;
            }
        } else if (s->dir[i] < 0) {
            t = s->speed[i];
            r = t + s->accel;
            if (r >= 0 && t < 0) {
                s->speed[i] = -t;
            } else {
                s->speed[i] = r;
            }
            if (s->rot[i] < s->base[i]) {
                continue;
            }
            d = s->swing[i] - s->decay;
            s->swing[i] = d;
            if (s->decay < d) {
                s->speed[i] = d;
                s->dir[i] = 1;
            } else {
                s->dir[i] = 0;
            }
        }
    }
    if (s->dir[0] == 0 && s->dir[1] == 0 && s->dir[2] == 0) {
        o->timer = 0;
    } else {
        o->timer = 1;
    }
}
