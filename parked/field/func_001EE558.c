/* score 150 */
#include "common.h"

#pragma nosched
struct GphGaObject;
struct GphModel;
struct GphMotion;
struct GphPart;
struct GphPart *func_00216C98(struct GphModel *, s32);
struct GphModel;
struct GphPart;
struct OccCond;
struct OccEntry;
struct GphModel *func_0020DD80();
void func_001EE558(struct OccEntry *);
typedef f32 FVECTOR[4];
typedef s32 IVECTOR[4];
typedef f32 FMATRIX[4][4];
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
    union  {
        f32 f[3];
        s32 i[3];
    } to;
    u16 interval;
    s16 save;
    f32 accel;
    s16 seForward;
    s16 seBackward;
    f32 from[3];
    union  {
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
    union  {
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
    u8 padC[4];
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
    union  {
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
struct GphModel;
typedef struct GphMotion {
    s32 unk0;
    u16 frameCount;
    u8 pad6[2];
    u16 flags;
    u16 unkA;
    u16 partCount;
    u16 playFlags;
} GphMotion;
typedef struct GphMotSlot {
    GphMotion *motion;
    f32 frame;
} GphMotSlot;
typedef struct GphGaObject {
    u8 mode;
    u8 flags;
    u8 clip;
    u8 unk3;
    u8 pad4[4];
    s32 texId;
    u8 *vtxPkt;
    FVECTOR center;
    f32 radius;
    void *deformBuf0;
    f32 unk28;
    void *deformBuf1;
    f32 unk30;
    void *envUv;
    f32 *ambient;
    s32 lightBlock;
    s32 unk40;
    s32 triCount;
    s32 vtxCount;
    u16 *skin;
    void *indices;
    s32 gsPkt;
    s32 mtx;
    void *mtx2;
    FVECTOR *verts;
    void *normals;
    void *uvs;
    void *colors;
    f32 unk70;
    f32 unk74;
    f32 uOffset;
    f32 vOffset;
} GphGaObject;
typedef struct GphPart {
    s32 unk0;
    s32 id;
    u16 flags;
    u8 unkA;
    u8 motionSlot;
    f32 *mtx;
    FVECTOR pos;
    IVECTOR rot;
    FVECTOR scale;
    GphGaObject *gaObjs;
    GphGaObject *gaObjsCopy;
    u16 child;
    u16 next;
    u16 groupPartCount;
    u8 pad4E[2];
    u8 drawFlags;
    u8 drawn;
    u16 unk52;
    u16 attr;
    u16 gsFlags;
    u8 alphaFix;
    u8 unk59;
    u8 unk5A;
    u8 prio;
    u8 effect;
    u8 pad5D;
    u16 gaObjCount;
    s16 uvScroll[4];
    s32 gsPkt;
    void *skinBuf;
    FVECTOR color;
    FVECTOR ambient;
    FVECTOR cullSphere;
} GphPart;
typedef struct GphModel {
    s32 unk0;
    s32 objId;
    u16 flags;
    s8 cull;
    u8 unkB;
    f32 *mtx;
    FVECTOR pos;
    IVECTOR rot;
    FVECTOR scale;
    u16 partCount;
    u8 pad42[2];
    GphPart *parts;
    f32 *restMtx;
    FMATRIX *viewMtx;
    f32 cullScale;
    u32 pktSize;
    GphGaObject *gaObjs;
    u16 gaObjCount;
    u8 pad5E[2];
    FVECTOR cullSphere;
    s32 motionMode;
    f32 blend;
    u8 pad78[8];
    GphMotSlot motion[2];
} GphModel;

void func_001EE558(OccEntry *o) {
    OccShake *s = (OccShake *) (((u8 *) o) + 0x20);
    GphModel *e;
    GphPart *n;
    s32 i;
    s32 t;
    s32 d;
    s32 r;
    e = func_0020DD80(((OccShake *) (((u8 *) o) + 0x20))->id, d);
    if (s->part != 0) {
        n = func_00216C98(e, s->part);
    } else {
        n = (void *) 0;
    }
    for (i = 0; i < 3; i++) {
        if (s->wait[i] != 0) {
            s->wait[i]--;
            continue;
        }
        if (s->dir[i] == 0) {
            continue;
        }
        t = s->speed[i] + s->rot[i];
        do {
            s->rot[i] = t;
        }
        while (0);
        if (n != ((void *) 0)) {
            n->rot[i] = t;
        } else {
            e->rot[i] = t;
        }
        if (s->dir[i] > 0) {
            t = s->speed[i];
            r = t - s->accel;
            if ((r <= 0) && (t > 0)) {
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
        } else
            if (s->dir[i] < 0) {
            t = s->speed[i];
            r = t + s->accel;
            if ((r >= 0) && (t < 0)) {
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
    if (((s->dir[0] == 0) && (s->dir[1] == 0)) && (s->dir[2] == 0)) {
        o->timer = 0;
    } else {
        o->timer = 1;
    }
}
