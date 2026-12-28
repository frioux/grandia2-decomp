#include "common.h"
#include "field_occ.h"
#pragma cc 991111-01

typedef struct VuVec3 {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;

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
struct VuVec3;
struct OccCond;
struct OccEntry;
struct VuVec3;
f32 OccEase(s32, f32);
void OccInterpVec(struct OccEntry *, struct VuVec3 *);
void OccInterpVec(OccEntry *a, VuVec3 *out) {
    OccTween *m = (( OccTween *)((u8 *)(a) + 0x20));
    f32 t;

    if (a->state == 4) {
        m->count++;
        if (m->count >= m->time) {
            if (a->flags & 0x400) {
                out->x = m->from[0];
                out->y = m->from[1];
                out->z = m->from[2];
            } else {
                out->x = m->to.f[0];
                out->y = m->to.f[1];
                out->z = m->to.f[2];
            }
            return;
        }
    } else if (a->state == 6) {
        m->count--;
        if (m->count <= 0) {
            out->x = m->from[0];
            out->y = m->from[1];
            out->z = m->from[2];
            return;
        }
    } else {
        return;
    }
    t = OccEase(m->ease - 1, (f32)m->count / (f32)m->time);
    out->x = m->from[0] + m->delta.f[0] * t;
    out->y = m->from[1] + m->delta.f[1] * t;
    out->z = m->from[2] + m->delta.f[2] * t;
}
