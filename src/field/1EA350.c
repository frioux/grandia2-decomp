#include "common.h"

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
typedef s32 IVECTOR[3];
typedef f32 FMATRIX[4][4] __attribute__((aligned(16)));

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

void func_001E3F18(OccEntry *);
GphModel *func_0020DD80(s16);
GphPart *func_00216C98(GphModel *, s32);
EvtArea *func_001E1B18(s16);
Fog *func_0021F738(s16);
void func_001E72F8(GphPart *, f32 *);
void func_001E6B88(GphModel *, f32 *);

void func_001EA350(OccEntry *obj) {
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
            e = func_0020DD80(s->id);
            if (e == 0) {
                func_001E3F18(obj);
                return;
            }
            if (obj->flags & 0x100) {
                e2 = func_00216C98(e, s->part);
                if (e2 == 0) {
                    func_001E3F18(obj);
                    return;
                }
                func_001E72F8(e2, s->from);
            } else {
                func_001E6B88(e, s->from);
            }
            break;
        case 1:
            e3 = func_001E1B18(s->id);
            if (e3 == 0) {
                func_001E3F18(obj);
                return;
            }
            s->from[0] = e3->scale[0];
            s->from[1] = e3->scale[1];
            s->from[2] = e3->scale[2];
            break;
        case 2:
            e4 = func_0021F738(s->id);
            if (e4 == 0) {
                func_001E3F18(obj);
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
