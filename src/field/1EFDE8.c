#include "common.h"
#include "field_occ.h"

struct GphLight;
struct VuVec3;
struct VuVec4;
struct FldLightRec;
struct OccCond;
struct OccEntry;
struct VuVec3;
struct VuVec4;
struct FldLightRec *FldPointLightGet(s16);
void OccEnd(struct OccEntry *);
void OccLightForwardStart(s16 *);
void OccRotToVecStub(void *, void *);

typedef f32 FVECTOR[3];

typedef struct VuVec3 {
    f32 x;
    f32 y;
    f32 z;
} VuVec3;

typedef struct VuVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} VuVec4;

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

typedef struct GphLight {
    u8 pad0[0x10];
    f32 dir[3];
    f32 range[3];
    f32 color[3];
    u8 pad34[8];
    f32 intensity[2];
} GphLight;
typedef struct {
    VuVec3 pos;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
} Mark;
extern Mark occLightSaveSlots[];
void OccLightForwardStart(s16 *arg0) {
    OccEntry *obj = (OccEntry *)arg0;
    OccTween *a = (( OccTween *)((u8 *)(obj) + 0x20));
    VuVec4 r;
    GphLight *e;
    Mark *m;

    e = FldPointLightGet(a->id);
    if (e == ((void *)0)) {
        OccEnd(obj);
        return;
    }
    m = ((void *)0);
    if (a->save == 1 && a->id < 16) {
        m = &occLightSaveSlots[a->id];
    }
    obj->timer = a->time;
    switch (a->ease) {
    case 0:
        a->delta.f[0] = a->to.f[0];
        a->delta.f[1] = a->to.f[1];
        a->delta.f[2] = a->to.f[2];
        break;
    case 1 ... 4:
        switch (a->target) {
        case 0:
            a->from[0] = e->color[0];
            a->from[1] = e->color[1];
            a->from[2] = e->color[2];
            if (m != ((void *)0)) {
                m->pos.x = e->color[0];
                m->pos.y = e->color[1];
                m->pos.z = e->color[2];
            }
            break;
        case 1:
            a->from[0] = e->range[0];
            a->from[1] = e->range[1];
            if (m != ((void *)0)) {
                m->unkC = e->range[0];
                m->unk10 = e->range[1];
            }
            break;
        case 2:
            a->from[0] = e->intensity[0];
            a->from[1] = e->intensity[1];
            if (m != ((void *)0)) {
                m->unk14 = e->intensity[0];
                m->unk18 = e->intensity[1];
            }
            break;
        case 3:
            r.x = -e->dir[0];
            r.y = -e->dir[1];
            r.z = -e->dir[2];
            OccRotToVecStub(&r, a->from);
            if (m != ((void *)0)) {
                m->unk1C = a->from[0];
                m->unk20 = a->from[1];
            }
            break;
        }
        if (a->save == 2 && a->id < 16) {
            m = &occLightSaveSlots[a->id];
            switch (a->target) {
            case 0:
                a->to.f[0] = m->pos.x;
                a->to.f[1] = m->pos.y;
                a->to.f[2] = m->pos.z;
                break;
            case 1:
                a->to.f[0] = m->unkC;
                a->to.f[1] = m->unk10;
                a->to.f[2] = 0.0f;
                break;
            case 2:
                a->to.f[0] = m->unk14;
                a->to.f[1] = m->unk18;
                a->to.f[2] = 0.0f;
                break;
            case 3:
                a->to.f[0] = m->unk1C;
                a->to.f[1] = m->unk20;
                a->to.f[2] = 0.0f;
                break;
            }
        }
        a->delta.f[0] = a->to.f[0] - a->from[0];
        a->count = 0;
        a->delta.f[1] = a->to.f[1] - a->from[1];
        a->delta.f[2] = a->to.f[2] - a->from[2];
        break;
    }
}
