#include "common.h"
#include "field_occ.h"

struct OccCond;
struct OccEntry;
s32 EvtAreaGetResult(s32);
s32 EvtFlagGetByType(s32, s32);
void OccCallBackward(struct OccEntry *);
void OccCallBackwardStart(struct OccEntry *);
void OccCallBegin(struct OccEntry *);
void OccCallForward(struct OccEntry *);
void OccCallForwardStart(struct OccEntry *);
s32 OccCondCheck(struct OccCond *);
void OccEnd(struct OccEntry *);
void OccUpdate(void);
void OccWake(s16);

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
typedef struct OccTable {
    s32 count;
    OccEntry *items;
} OccTable;
extern OccTable *occTable;
extern s16 D_00238F70[];
void OccUpdate(void) {
    s32 pass;
    s32 i;
    OccEntry *e;
    s32 r;
    s32 r2;

    if (EvtFlagGetByType(1, 0xC4)) {
        return;
    }
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < occTable->count; i++) {
            e = &occTable->items[i];
            if (D_00238F70[e->kind] != pass) {
                continue;
            }
            if (e->flags & 0x10) {
                switch (e->state) {
                case 0:
                    break;
                case 1:
                    if (OccCondCheck(&e->cond) == 0) {
                        e->state = 0;
                        e->flags &= ~(0x10 | 0x20);
                        break;
                    }
                    e->state = 2;
                    e->flags &= ~0x20;
                    e->timer = e->unk1A;
                case 2:
                    if (e->timer > 0) {
                        e->timer--;
                        break;
                    }
                    e->state = 3;
                    e->timer = e->unk1C;
                    OccCallBegin(e);
                    if (!(e->flags & 0x10)) {
                        break;
                    }
                case 3:

                state3:
                    if (e->timer > 0) {
                        e->timer--;
                        break;
                    }
                    e->state = 4;
                    OccCallForwardStart(e);
                    if (e->flags & 0x10) {
                        if (e->timer > 0) {
                            e->timer--;
                            OccCallForward(e);
                        } else {
                            OccEnd(e);
                        }
                    }
                    break;
                case 4:
                    if (e->timer > 0) {
                        e->timer--;
                        OccCallForward(e);
                        break;
                    }
                    if (e->flags & 0x40) {
                        r2 = EvtAreaGetResult(e->unk6);
                        if (((r2 & 0xF) >> 1) == 3 && (r2 & 1)) {
                            break;
                        }
                        e->state = 5;
                        e->timer = e->unk1E;
                        goto state5;
                    }
                    if ((e->flags & 0x1) && !(e->flags & 0x20)) {
                        e->state = 3;
                        e->timer = e->unk1C;
                        goto state3;
                    }
                    OccEnd(e);
                    break;
                case 5:
                state5:
                    if (e->timer > 0) {
                        e->timer--;
                        break;
                    }
                    e->state = 6;
                    OccCallBackwardStart(e);
                case 6:
                    if (e->timer > 0) {
                        e->timer--;
                        OccCallBackward(e);
                        break;
                    }
                    if ((e->flags & 0x1) && !(e->flags & 0x20)) {
                        e->state = 3;
                        e->timer = e->unk1C;
                        goto state3;
                    }
                    OccEnd(e);
                    break;
                default:
                    e->state = 0;
                    e->flags &= ~(0x10 | 0x20);
                    break;
                }
            } else {

                if ((*(u32 *)((u8 *)e + 0x14) & 0x820000) == 0x20000
                    && OccCondCheck(&e->cond) == 1) {
                    e->flags |= 0x80;
                    OccWake(i);
                }
                r = EvtAreaGetResult(e->unk6);
                if (e->kind == 12) {
                    if (r & 0xF0) {
                        *(u16 *)&e->params.raw[0xC] = r >> 4;
                        OccWake(i);
                    }
                } else {
                    switch ((r & 0xE) >> 1) {
                    case 0:
                    case 1:
                    case 3:
                    case 4:
                        if (r & 1) {
                            OccWake(i);
                        }
                        break;
                    case 2:
                        if (r & 1) {
                            OccWake(i);
                        }
                        break;
                    }
                }
            }
        }
    }
}
