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

struct GphPart *func_00216C98(struct GphModel *, s32);
struct OccCond;
struct OccEntry;
struct GphModel *func_0020DD80(s32);
void OccObjParamForward(struct OccEntry *);

typedef f32 FVECTOR[3];
typedef s32 IVECTOR[3];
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

extern f32 occObjParamSlots[];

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

void func_0021C900(GphModel *, s32);
void OccObjParamForward(OccEntry *o) {
    OccObjParam *s = (( OccObjParam *)((u8 *)(o) + 0x20));
    GphModel *m;
    s32 i;
    s32 j;

    switch (s->type) {
    case 0:
        switch (s->op) {
        case 0:
            for (i = 0; i <= s->last; i++) {
                GphModel *e = func_0020DD80(s->id + i);
                if (e != ((void *)0)) {
                    e->cullSphere[3] = s->value;
                }
            }
            break;
        case 1: {
            GphModel *e = func_0020DD80((( OccObjParam *)((u8 *)(o) + 0x20))->id);
            if (o->timer == 0) {
                e->cullSphere[3] = s->saved;
            }
            break;
        }
        case 2: {
            GphModel *e = func_0020DD80((( OccObjParam *)((u8 *)(o) + 0x20))->id);
            occObjParamSlots[s->slot] = e->cullSphere[3];
            e->cullSphere[3] = s->value;
            break;
        }
        case 3: {
            GphModel *e = func_0020DD80((( OccObjParam *)((u8 *)(o) + 0x20))->id);
            e->cullSphere[3] = occObjParamSlots[s->slot];
            break;
        }
        }
        break;
    case 1:
        if (s->part == 0) {
            for (j = 0; j <= s->last; j++) {
                m = func_0020DD80(s->id + j);
                if (m != ((void *)0)) {
                    func_0021C900(m, s->unk14);
                }
            }
        } else {
            m = func_0020DD80((( OccObjParam *)((u8 *)(o) + 0x20))->id);
            if (m != ((void *)0)) {
                for (j = 0; j <= s->last; j++) {
                    GphPart *n = func_00216C98(m, s->part + j);
                    if (n != ((void *)0)) {
                        if (s->unk14 == 0) {
                            n->gsFlags = (s16)n->gsFlags & ~1;
                        } else {
                            n->gsFlags |= 1;
                        }
                    }
                }
            }
        }
        break;
    case 2:
        for (j = 0; j <= s->last; j++) {
            GphModel *e = func_0020DD80(s->id + j);
            if (e != ((void *)0)) {
                if (s->unk14 == 0) {
                    e->drawFlags &= ~2;
                } else {
                    e->drawFlags |= 2;
                }
            }
        }
        break;
    }
}
