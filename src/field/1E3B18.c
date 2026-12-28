#include "common.h"

struct OccCond;
struct OccEntry;
s32 func_001E20D0(s32);
s32 func_001F32C8(s32, s32);
void func_001E4030(struct OccEntry *);
void func_001E3FF0(struct OccEntry *);
void func_001E3ED8(struct OccEntry *);
void func_001E3FB0(struct OccEntry *);
void func_001E3F70(struct OccEntry *);
s32 func_001F3170(struct OccCond *);
void func_001E3F18(struct OccEntry *);
void func_001E3B18(void);
void func_001E4080(s16);

typedef struct OccCondTerm {
    s16 type;
    s16 id;
    s16 value;
} OccCondTerm;

typedef struct OccCond {
    u16 op;
    OccCondTerm terms[2];
} OccCond;

typedef struct OccMapJump {
    s16 map;
    s16 entrance;
    s16 fade;
    s16 fadeTime;
    s16 walkDir;
    u16 unkA;
    f32 x;
    f32 z;
    s8 unk14;
    s8 unk15;
    s16 wait;
    s16 frame;
} OccMapJump;

typedef struct OccTween {
    s16 target;
    s16 ease;
    s16 id;
    s16 part;
    s16 last;
    s16 time;
    union {
        f32 f[3];
        s32 i[3];
    } to;
    u16 interval;
    s16 save;
    f32 accel;
    s16 seForward;
    s16 seBackward;
    f32 from[3];
    union {
        f32 f[3];
        s32 i[3];
    } delta;
    s16 count;
} OccTween;

typedef struct OccSwitch {
    s16 target;
    s16 mode;
    s16 id;
    s16 part;
    s16 last;
    u16 time;
    s16 interval;
    s16 ramp;
    s16 unk10;
    s16 cur;
    s16 wait;
} OccSwitch;

typedef struct OccMotion {
    s16 target;
    s16 id;
    s16 unk4;
    s16 mot;
    s16 loops;
    s16 blend;
    f32 length;
    s32 model;
    f32 frame;
    s16 loop;
} OccMotion;

typedef struct OccMotionCtrl {
    s16 skip;
    s16 target;
    s16 id;
    s16 op;
    f32 value;
    s16 unkC;
} OccMotionCtrl;

typedef struct OccPartFlip {
    s16 id;
    s16 first;
    s16 last;
    s16 period;
    s32 model;
    s16 wait;
    s16 cur;
} OccPartFlip;

typedef struct OccPath {
    s16 path;
    s16 target;
    s16 id;
    s16 big;
    s16 slot;
    s16 frame;
    s16 wait;
} OccPath;

typedef struct OccPartPair {
    s16 id;
    s16 part[2];
    s16 mode;
    union {
        s32 i[3];
        f32 f[3];
    } step;
    u16 lag;
    s16 count;
    u16 delay;
    s16 se;
    u8 pad1C[0x18];
    s16 done[2];
    s16 wait[2];
} OccPartPair;

typedef struct OccTrap {
    s16 damage;
    s16 knock;
    s16 dir;
    s16 size;
    f32 unk8;
    f32 scale;
    u16 hit;
    u16 stun;
} OccTrap;

typedef struct OccCamScript {
    s16 mode;
    s16 script;
} OccCamScript;

typedef struct OccShake {
    u8 id;
    u8 part;
    u8 delay[3];
    u8 decayMode;
    u8 pad6[2];
    s32 amp[3];
    s32 accel;
    s32 base[3];
    s32 decay;
    u8 pad28[2];
    u8 wait[3];
    s8 dir[3];
    s32 speed[3];
    s32 rot[3];
    s32 swing[3];
} OccShake;

typedef struct OccSound {
    f32 pos[3];
    
    s16 se;
    s16 unk12;
    u16 mode;
} OccSound;

typedef struct OccObjParam {
    s16 id;
    s16 part;
    s16 last;
    s16 type;
    s16 op;
    u8 padA[2];
    f32 value;
    u16 time;
    s16 slot;
    s16 unk14;
    u8 pad16[2];
    f32 saved;
} OccObjParam;

typedef struct OccChrFlag {
    s16 target;
    s16 id;
    s16 op;
    s16 clear;
    u16 aiMode;
} OccChrFlag;

typedef struct OccLadder {
    f32 end0[3];
    f32 end1[3];
    f32 unk18;
} OccLadder;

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

typedef struct OccFogFade {
    u8 rgb[3];
    u8 pad3;
    s16 color[3];
    s16 time;
    s16 unkC;
    u8 padE[2];
    f32 to[4];
    f32 colorDelta[3];
    f32 delta[4];
    f32 from[4];
    s16 colorFrom[3];
    s16 count;
    s16 mode;
} OccFogFade;

typedef struct OccMisc {
    s16 unk0;
    s16 unk2;
    u32 op;
    u32 unk8;
    s32 unkC;
    u8 pad10[4];
    s32 unk14;
    s32 unk18;
    s16 wait;
} OccMisc;

typedef struct OccUvScroll {
    s16 unk0;
    s16 ease;
    s16 id;
    s16 part;
    s16 last;
    s16 time;
    s32 u;
    s32 v;
} OccUvScroll;

typedef struct OccStateSet {
    s16 op;
    s16 value;
    s16 unk4;
    u8 unk6;
    u8 pad7;
    u16 type;
    s16 id;
} OccStateSet;

typedef struct OccMovie {
    u8 movie;
} OccMovie;

typedef struct OccAlphaPulse {
    s16 ease;
    s16 target;
    s16 id;
    s16 last;
    s16 alpha;
    s16 timeIn;
    u16 alphaEnd;
    s16 timeOut;
    s16 hold;
    u16 backTime;
    s16 start[8];
    s16 end[8];
    s16 phase;
    s16 frame;
    s16 delta[8];
} OccAlphaPulse;

typedef struct OccPartCollapse {
    u8 id;
    u8 first;
    u8 last;
    u8 ease;
    u8 expand;
    u8 time;
    u8 backTime;
    u8 jitter[3];
    u8 padA;
    u8 frame;
    s16 pos[12][3];
} OccPartCollapse;

typedef struct OccWipe {
    s16 param1;
    s8 type;
    u8 pad3;
    s8 param0;
} OccWipe;

typedef struct OccMotionTimed {
    s16 target;
    s16 id;
    s16 unk4;
    s16 mot;
    s16 nextMot;
    s16 turn;
    s16 turnEnd;
    s8 blend;
    s8 rootMove;
    f32 speed;
    f32 unk14;
    s32 model;
    f32 turnStep;
    f32 length;
    union {
        s32 i;
        f32 f;
    } frame;
} OccMotionTimed;

typedef struct OccChrFlags {
    s16 target;
    s16 id;
    s8 op[11];
} OccChrFlags;

typedef struct OccLensFlare {
    s16 enable;
    s16 x;
    s16 y;
    s16 z;
} OccLensFlare;

typedef struct OccScreenFx {
    u8 effect;
    u8 noHold;
    s16 time;
    s16 unk4;
    u8 pad6[2];
    f32 unk8;
    f32 unkC;
} OccScreenFx;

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

typedef struct OccMapReload {
    u8 unk0;
    u8 unk1;
} OccMapReload;

typedef struct OccVibrate {
    u16 time;
    u8 motor;
    u8 level;
} OccVibrate;

typedef struct OccChrFace {
    u8 target;
    u8 noBlink;
    u16 id;
    u8 face;
} OccChrFace;

typedef struct OccChrTurn {
    u8 toChr;
    u8 target;
    u8 otherTarget;
    u8 mode;
    u16 id;
    u16 otherId;
    f32 speed;
    f32 angle;
    u8 unk10;
} OccChrTurn;

typedef struct OccChrLook {
    u8 toChr;
    u8 target;
    u8 otherTarget;
    u8 mode;
    u16 id;
    u16 otherId;
    f32 speed;
    f32 unkC;
    f32 angle;
} OccChrLook;

typedef struct OccParticle {
    u16 effect;
    u8 pad2[2];
    s32 start;
    u8 pad8[8];
    f32 pos[4];
    f32 rot[4];
} OccParticle;

typedef struct OccQuake {
    u16 mode;
    u8 pad2[2];
    f32 strength;
    s32 time;
} OccQuake;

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
extern OccTable *D_00238F68;
extern s16 D_00238F70[];
void func_001E3B18(void) {
    s32 pass;
    s32 i;
    OccEntry *e;
    s32 r;
    s32 r2;

    if (func_001F32C8(1, 0xC4)) {
        return;
    }
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < D_00238F68->count; i++) {
            e = &D_00238F68->items[i];
            if (D_00238F70[e->kind] != pass) {
                continue;
            }
            if (e->flags & 0x10) {
                switch (e->state) {
                case 0:
                    break;
                case 1:
                    if (func_001F3170(&e->cond) == 0) {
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
                    func_001E3ED8(e);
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
                    func_001E3F70(e);
                    if (e->flags & 0x10) {
                        if (e->timer > 0) {
                            e->timer--;
                            func_001E3FB0(e);
                        } else {
                            func_001E3F18(e);
                        }
                    }
                    break;
                case 4:
                    if (e->timer > 0) {
                        e->timer--;
                        func_001E3FB0(e);
                        break;
                    }
                    if (e->flags & 0x40) {
                        r2 = func_001E20D0(e->unk6);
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
                    func_001E3F18(e);
                    break;
                case 5:
                state5:
                    if (e->timer > 0) {
                        e->timer--;
                        break;
                    }
                    e->state = 6;
                    func_001E3FF0(e);
                case 6:
                    if (e->timer > 0) {
                        e->timer--;
                        func_001E4030(e);
                        break;
                    }
                    if ((e->flags & 0x1) && !(e->flags & 0x20)) {
                        e->state = 3;
                        e->timer = e->unk1C;
                        goto state3;
                    }
                    func_001E3F18(e);
                    break;
                default:
                    e->state = 0;
                    e->flags &= ~(0x10 | 0x20);
                    break;
                }
            } else {

                if ((*(u32 *)((u8 *)e + 0x14) & 0x820000) == 0x20000
                    && func_001F3170(&e->cond) == 1) {
                    e->flags |= 0x80;
                    func_001E4080(i);
                }
                r = func_001E20D0(e->unk6);
                if (e->kind == 12) {
                    if (r & 0xF0) {
                        *(u16 *)&e->params.raw[0xC] = r >> 4;
                        func_001E4080(i);
                    }
                } else {
                    switch ((r & 0xE) >> 1) {
                    case 0:
                    case 1:
                    case 3:
                    case 4:
                        if (r & 1) {
                            func_001E4080(i);
                        }
                        break;
                    case 2:
                        if (r & 1) {
                            func_001E4080(i);
                        }
                        break;
                    }
                }
            }
        }
    }
}
