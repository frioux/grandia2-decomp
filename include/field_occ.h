#ifndef FIELD_OCC_H
#define FIELD_OCC_H

#include "common.h"
#include "field_party.h"

/* The field's OCC objects: doors, switches, moving floors, traps and so on.
 * Each has a kind, which picks its handlers from tables indexed by kind, and
 * that kind's parameters. */

typedef struct OccCondTerm {
    s16 type;
    s16 id;
    s16 value;
} OccCondTerm;

typedef struct OccCond {
    u16 op;
    OccCondTerm terms[2];
} OccCond;

/* OccMapJump.fade */
#define OCC_FADE_NONE 0
#define OCC_FADE_BLACK 1
#define OCC_FADE_WHITE 2
#define OCC_FADE_BATTLE 3           /* the battle's transition */

typedef struct OccMapJump {
    s16 map;
    s16 entrance;
    s16 fade;           /* OCC_FADE_*, with OCC_OPTION_1; else black */
    s16 fadeTime;
    s16 walkDir;        /* 0 stays, 1 to 8 by eighths, 9 to (x, z) */
    u16 compassZone;    /* its low byte is stored as SaveStatus.compassZone */
    f32 x;
    f32 z;
    s8 guestAttached;   /* its animation is played out too */
    s8 guestPerched;    /* likewise */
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

/* OccTween.target of the turning and scaling handlers */
#define OCC_TURN_OBJECT 0       /* and, with OCC_OPTION_1, its parts */
#define OCC_TURN_AREA 1
#define OCC_TURN_TENANT 2
#define OCC_TURN_CHARACTER 3    /* a party member by character */
#define OCC_TURN_PARTY_PLACE 4
#define OCC_TURN_BG 5
#define OCC_TURN_LENS_FLARE 6

/* and of the scaling handlers */
#define OCC_SCALE_OBJECT 0
#define OCC_SCALE_AREA 1
#define OCC_SCALE_BG 2

/* OccSwitch.target */
#define OCC_SWITCH_OBJECT 0         /* shown; with OCC_OPTION_1 parts of one */
#define OCC_SWITCH_AREA 1
#define OCC_SWITCH_SOUND 2          /* a sound emitter */
#define OCC_SWITCH_LIGHT 3          /* a point light */
#define OCC_SWITCH_OCC 4
#define OCC_SWITCH_OCCS 5
#define OCC_SWITCH_TENANT 6
#define OCC_SWITCH_PARTY 7
#define OCC_SWITCH_OCC_SLEEP 8      /* off only */
#define OCC_SWITCH_OCCS_SLEEP 9     /* off only */
#define OCC_SWITCH_FOG 10           /* the fog, and its background */
#define OCC_SWITCH_BG 11
#define OCC_SWITCH_PARTICLE 12
#define OCC_SWITCH_EMITTER 13       /* a particle emitter */
#define OCC_SWITCH_TREASURE 14
#define OCC_SWITCH_EMITTER_10 15    /* an emitter's flag 0x10 */
#define OCC_SWITCH_FLARE 16         /* a lens flare by number */
#define OCC_SWITCH_FLARES 17        /* lens flares by mask */

/* OccSwitch.mode */
#define OCC_SWITCH_OFF 0
#define OCC_SWITCH_ON 1
#define OCC_SWITCH_BLINK 2

typedef struct OccSwitch {
    s16 target;     /* OCC_SWITCH_* */
    s16 mode;       /* and these */
    s16 id;
    s16 part;
    s16 last;
    u16 time;
    s16 interval;
    s16 ramp;           /* of the blink's interval: 0 none, 1 faster, 2 slower */
    s16 prewarm;        /* frames a particle emitter turned on is run for */
    s16 cur;
    s16 wait;
} OccSwitch;

typedef struct OccMotion {
    s16 target;     /* OCC_WHO_*, 3 a party member by place */
    s16 id;
    s16 secondSet;  /* the number gets 0x80 */
    s16 mot;
    s16 loops;      /* 0: forever */
    s16 blend;
    f32 length;     /* the motion's last frame */
    FieldActorModel *model;
    f32 frame;
    s16 loop;       /* the run under way */
} OccMotion;

typedef struct OccMotionCtrl {
    s16 action;     /* 0 control a motion, 1 load a table's motions */
    s16 target;
    s16 id;
    s16 op;         /* OCC_MOTION_* */
    f32 speed;
    s16 table;
} OccMotionCtrl;

#define OCC_MOTION_STOP 0
#define OCC_MOTION_PAUSE 1
#define OCC_MOTION_RESUME 2
#define OCC_MOTION_END 3
#define OCC_MOTION_SPEED 4
#define OCC_MOTION_STEP 5       /* move by the root's offset, then stop */

typedef struct OccPartFlip {
    s16 id;
    s16 first;
    s16 last;
    s16 period;     /* frames each part is shown */
    FieldActorModel *model;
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

/* what OccPartPair moves */
#define OCC_PAIR_ANGLE 0
#define OCC_PAIR_POSITION 1
#define OCC_PAIR_SCALE 2

typedef struct OccTrap {
    s16 damage;         /* 1 to 3: 5, 10 or 15 percent of the maximum HP */
    s16 knock;          /* 1 pushed back, 2 thrown; else stays */
    s16 dir;            /* 0 away from where it faces, 1 to 8 by eighths */
    s16 size;           /* of the throw */
    f32 depth;          /* with OCC_OPTION_3 */
    s16 mask;           /* who is inside */
} OccTrap;

/* hides an object while the camera looks from the given angles */
typedef struct OccCamHide {
    s16 id;
    s16 part;
    s16 last;
    s16 area;           /* shown while the leader is in this area; < 0: none */
    f32 pitch[2];       /* degrees, with OCC_OPTION_2 */
    f32 yaw[2];         /* with OCC_OPTION_3 */
    u8 pad18[4];
    s16 shown;
} OccCamHide;

typedef struct OccPlaySe {
    s16 se;
    s16 unk2;           /* set by the map; the handler does not read it */
} OccPlaySe;

typedef struct OccCamScript {
    s16 mode;           /* 0 starts the script */
    s16 script;
    f32 pos[3];         /* the map sets these; the handler does not read them */
    f32 at[3];
    s16 extra[4];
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
    s16 unk12;          /* never read */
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
    s16 slot;           /* where the old radius is kept */
    s16 on;             /* of types 1 and 2 */
    u8 pad16[2];
    f32 saved;
} OccObjParam;

/* OccChrFlag.op that is not one of a flag */
#define OCC_CHR_OP_BATTLE 0
#define OCC_CHR_OP_AI_MODE 1
#define OCC_CHR_OP_RELOAD 12        /* a tenant's battle slots */

typedef struct OccChrFlag {
    s16 target;         /* 0 a tenant, 1 a party member */
    s16 id;
    s16 op;             /* OCC_CHR_OP_*, else which flag */
    s16 clear;
    u16 aiMode;
} OccChrFlag;

typedef struct OccLadder {
    f32 end0[3];
    f32 end1[3];
    f32 angle;
} OccLadder;

/* OccChrMove.target */
#define OCC_MOVE_TENANT 0
#define OCC_MOVE_MEMBER 1           /* by character */
#define OCC_MOVE_FOLLOWERS 2        /* to the leader */
#define OCC_MOVE_GUEST_TO_PERCH 3
#define OCC_MOVE_GUEST_ON_PERCH 4
#define OCC_MOVE_PLACE 5            /* a party member by place */
#define OCC_MOVE_TENANT_TO_LEADER 6

/* OccChrMove.mode */
#define OCC_MOVE_BY_SPEED 0
#define OCC_MOVE_IN_TIME 1

typedef struct OccChrMove {
    s16 target;
    s16 id;
    f32 pos[3];
    f32 speed;
    s16 yaw;
    s16 mode;
    s16 time;
    s16 area;
    f32 vel[3];
} OccChrMove;

typedef struct OccFogFade {
    s32 color;
    s16 to[3];
    s16 time;
    u16 haze;
    s16 unkE;           /* never read */
    f32 range[2];
    f32 z[2];
    f32 colorStep[3];
    f32 rangeStep[2];
    f32 zStep[2];
    f32 rangeFrom[2];
    f32 zFrom[2];
    s16 colorFrom[3];
    s16 count;
    s16 mode;
} OccFogFade;

typedef struct OccMisc {
    s16 unk0;           /* never read */
    s16 unk2;           /* never read */
    u32 op;
    u32 unk8;           /* never read */
    s32 unkC;           /* never read */
    u8 pad10[4];
    s32 unk14;          /* never read */
    s32 unk18;          /* never read */
    s16 wait;
} OccMisc;

typedef struct OccUvScroll {
    s16 id;         /* the model */
    s16 part;       /* 0 to 0: all of its parts */
    s16 last;
    s16 unk6;           /* never read */
    f32 u;          /* 0, 0 stops the scrolling */
    f32 v;
} OccUvScroll;

/* hangs a model on a part of another, or takes it off */
typedef struct OccPartTexAttach {
    s16 attach;     /* OCC_ATTACH_* */
    s16 kind;       /* OCC_WHO_* */
    s16 owner;
    s16 bone;
    s16 prop;
    s16 unkA;           /* never read */
} OccPartTexAttach;

#define OCC_ATTACH_ON 0
#define OCC_ATTACH_OFF 1

typedef struct OccScript {
    u16 msg;
    u16 unk2;           /* always 1; the handler does not read it */
    f32 pos[3];         /* the leader turns to it, with OCC_OPTION_1 */
} OccScript;

/* the fog of one time of day, in the map's camera settings */
typedef struct TimeFog {
    u8 unk0[0x58];
    f32 color[3];
    f32 z0;
    f32 z1;
    f32 z2;
    f32 z3;
} TimeFog;

/* the map's camera settings */
typedef struct FldCamConfig {
    u8 unk0[0xC];
    f32 yaw;
    u8 unk10[0x3C];
    TimeFog *fogs;
} FldCamConfig;

typedef struct OccStateSet {
    s16 action;         /* OCC_SET_* */
    s16 on;
    s16 time;           /* of the fog's change */
    s16 flagType;
    s16 flagId;
    u8 padA[2];
    f32 colorStep[3];
    f32 rangeStep[2];
    f32 zStep[2];
    f32 rangeFrom[2];
    f32 zFrom[2];
    s16 colorFrom[3];
    s16 count;
} OccStateSet;

#define OCC_SET_FLAG 0
#define OCC_SET_INPUT_LOCK 1
#define OCC_SET_FOLLOWERS_STOP 2
#define OCC_SET_MAP_FOG 3       /* fade back to the map's fog */
#define OCC_SET_MINI_GAME 4
#define OCC_SET_LANE_GAME 5
#define OCC_SET_PARTY_STATE 6

typedef struct OccMovie {
    s16 movie;
} OccMovie;

/* a background picture of the map */
typedef struct FldBg {
    u8 unk0[5];
    u8 flags;       /* 2: shown */
    u8 unk6[2];
    f32 scale[2];
    f32 angle;
    f32 pos[2];
} FldBg;

typedef struct OccBg {
    s16 id;
    s16 release;        /* take its textures away, don't show it */
    s16 x;
    s16 y;
    f32 scaleY;
    f32 scaleX;
    f32 angle;
} OccBg;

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
    u16 type;       /* from 2 on stops the wipe */
    s16 x;
    s16 y;
} OccWipe;

typedef struct OccMotionTimed {
    s16 target;         /* OCC_WHO_*, 3 a party member by place */
    s16 id;
    s16 secondSet;      /* the number gets 0x80 */
    s16 mot;
    s16 nextMot;        /* the motion after it; 0: back to the standing one */
    s16 turn;           /* degrees turned over the motion */
    s16 turnEnd;        /* and at its end */
    s8 blend;
    s8 rootMove;
    f32 speed;          /* of the motion, with OCC_OPTION_2 */
    f32 nextSpeed;
    FieldActorModel *model;
    f32 turnStep;
    f32 length;
    union {
        s32 i;
        f32 f;
    } frame;
} OccMotionTimed;

/* a tenant's and a party member's flags to set or clear */
typedef struct OccChrFlags {
    s16 target;         /* 0 a tenant, 1 a party member, 2 one by place */
    s16 id;
    s8 op[11];          /* OCC_FLAG_OP_* for each flag */
} OccChrFlags;

#define OCC_FLAG_OP_SET 1
#define OCC_FLAG_OP_CLEAR 2

typedef struct OccLensFlare {
    u16 kind;
    s16 values[4];      /* a colour */
} OccLensFlare;

typedef struct OccScreenFx {
    u8 effect;
    u8 noHold;
    s16 time;
    s16 unk4;           /* never read */
    u8 pad6[2];
    f32 unk8;           /* never read */
    f32 unkC;           /* never read */
} OccScreenFx;

typedef struct OccMapEffect {
    f32 pos[3];
    u8 padC[4];
    u8 unk10;           /* never read */
    u8 pad11;
    u8 effect;
    u8 pad13;
    s16 id;
    s16 part;
    s16 unk18;          /* never read */
    s16 unk1A;          /* never read */
} OccMapEffect;

typedef struct OccCameraSetPos {
    f32 pos[3];
    u8 padC[4];
    s32 unk10;          /* never read */
    s32 unk14;          /* never read */
    s32 unk18;          /* never read */
    f32 unk1C;          /* never read */
    f32 fov;
    u8 unk24;           /* never read */
} OccCameraSetPos;

typedef struct OccMapReload {
    u8 unk0;            /* never read */
    u8 unk1;            /* never read */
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
    u8 unk10;           /* never read */
} OccChrTurn;

typedef struct OccChrLook {
    u8 toChr;
    u8 target;
    u8 otherTarget;
    u8 mode;
    u16 id;
    u16 otherId;
    f32 speed;
    f32 unkC;           /* never read */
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

/* OccMove.target */
#define OCC_MOVE_OBJ_OBJECT 0       /* and, with OCC_OPTION_1, its parts */
#define OCC_MOVE_OBJ_AREA 1
#define OCC_MOVE_OBJ_LIGHT 3
#define OCC_MOVE_OBJ_BG 4
#define OCC_MOVE_OBJ_TREASURE 5
#define OCC_MOVE_OBJ_FLARE 6        /* the lens flare's source */
#define OCC_MOVE_OBJ_FLARE_AT 7     /* and its offset on the screen */

typedef struct OccMove {
    s16 target;             /* OCC_MOVE_OBJ_* */
    s16 ease;
    s16 id;
    s16 part;
    s16 last;
    s16 time;
    f32 to[3];
    s16 interval;
    u8 pad1A[2];
    f32 accel;
    s16 sound;
    u8 pad22[2];
    f32 from[3];
    f32 delta[3];
    s16 count;
} OccMove;

/* a model's frame animation (kind 22) */
typedef struct OccFrameAnim {
    s16 id;
    u16 delay;
    s32 texture;            /* the texture swapped; its frames follow it */
    s32 count;
    s32 start;
    s32 loop;               /* the frame it goes back to */
    s32 end;
    s32 frame;
    s16 wait;
} OccFrameAnim;

typedef struct OccRain {
    s32 action;     /* OCC_RAIN_* */
    f32 setup;      /* the first of the rain's setup, which FldRainStart reads */
    f32 values[8];  /* and the rest of it */
    f32 fall;
    s32 preroll;    /* frames run before it is first seen */
    s32 flags[6];
} OccRain;

#define OCC_RAIN_START 0
#define OCC_RAIN_STOP 1
#define OCC_RAIN_CHANGE 2

/* what an occasion works on: an object of the map, a tenant or a party member */
#define OCC_WHO_OBJECT 0
#define OCC_WHO_TENANT 1
#define OCC_WHO_PARTY 2

typedef union OccParams {
    u8 raw[0x58];
    OccMapJump mapJump;
    OccScript script;
    OccFrameAnim frameAnim;
    OccMove move;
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
    OccPlaySe playSe;
    OccCamHide camHide;
    OccObjParam objParam;
    OccChrFlag chrFlag;
    OccLadder ladder;
    OccChrMove chrMove;
    OccFogFade fogFade;
    OccMisc misc;
    OccUvScroll uvScroll;
    OccPartTexAttach attach;
    OccStateSet stateSet;
    OccBg bg;
    OccMovie movie;
    OccAlphaPulse alphaPulse;
    OccPartCollapse partCollapse;
    OccWipe wipe;
    OccRain rain;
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

/* four on/off options of an occasion's record; what each does depends on the kind */
#define OCC_OPTION_1 0x100
#define OCC_OPTION_2 0x200
#define OCC_OPTION_3 0x400
#define OCC_OPTION_4 0x800

/* OccEntry.kind: which handlers it has */
#define OCC_KIND_SCRIPT 0
#define OCC_KIND_MAP_JUMP 1
#define OCC_KIND_MOVE 2
#define OCC_KIND_ROTATE 3
#define OCC_KIND_SCALE 4
#define OCC_KIND_SWITCH 5
#define OCC_KIND_ALPHA 6
#define OCC_KIND_MOTION 7
#define OCC_KIND_MOTION_CTRL 8
#define OCC_KIND_PART_FLIP 9
#define OCC_KIND_PATH 10
#define OCC_KIND_PART_PAIR 11
#define OCC_KIND_TRAP 12
#define OCC_KIND_CAM_HIDE 13
#define OCC_KIND_CAM_SCRIPT 14
#define OCC_KIND_SHAKE 15
#define OCC_KIND_SOUND 16
#define OCC_KIND_OBJ_PARAM 17
#define OCC_KIND_CHR_FLAG 18
#define OCC_KIND_LADDER 19
#define OCC_KIND_CHR_MOVE 20
#define OCC_KIND_FOG_FADE 21
#define OCC_KIND_FRAME_ANIM 22
#define OCC_KIND_LIGHT 23
#define OCC_KIND_UV_SCROLL 24
#define OCC_KIND_ATTACH 25
#define OCC_KIND_STATE_SET 26
#define OCC_KIND_MOVIE 27
#define OCC_KIND_BG 28
#define OCC_KIND_ALPHA_PULSE 29
#define OCC_KIND_PART_COLLAPSE 30
#define OCC_KIND_WIPE 31
#define OCC_KIND_RAIN 32
#define OCC_KIND_MOTION_TIMED 33
#define OCC_KIND_CHR_FLAGS 35
#define OCC_KIND_LENS_FLARE 36


/* an occasion's states, in the order it goes through them */
#define OCC_STATE_ASLEEP 0
#define OCC_STATE_WOKEN 1       /* its condition is still to be checked */
#define OCC_STATE_STARTING 2
#define OCC_STATE_DELAY 3
#define OCC_STATE_FORWARD 4
#define OCC_STATE_BACK_DELAY 5
#define OCC_STATE_BACKWARD 6

#define OCC_FLAG_LOOPS 1
#define OCC_FLAG_CONDITION 2    /* wakes itself once its condition holds */
#define OCC_FLAG_RUNNING 0x10
#define OCC_FLAG_STOPPING 0x20  /* finish this run, then stop looping */
#define OCC_FLAG_TWO_WAY 0x40   /* runs back once its area is left */
#define OCC_FLAG_SEEN 0x80      /* the condition has held */

typedef struct OccEntry {
    s16 timer;          /* frames left in the state */
    s16 state;          /* OCC_STATE_* */
    s16 id;
    s16 areaId;         /* the event area that wakes it */
    OccCond cond;
    u16 flags;          /* OCC_FLAG_* and OCC_OPTION_* */
    s16 kind;           /* picks the handlers */
    u16 startDelay;     /* frames before it begins */
    u16 delay;          /* and before each run forward */
    u16 backDelay;      /* and before the run back */
    OccParams params;
} OccEntry;

/* OccEntry's flags as bit fields. OccUpdate tests two of them at once, reading
 * the whole word around them, which only comes out of bit fields. */
typedef struct OccStartView {
    s32 before[5];      /* words, so that the view is word aligned */
    u16 value;          /* the end of the condition */
    u16 loops : 1;
    u16 condition : 1;  /* OCC_FLAG_CONDITION */
    u16 : 5;
    u16 seen : 1;       /* OCC_FLAG_SEEN */
    u16 : 8;
} OccStartView;

typedef struct OccTable {
    s32 count;
    OccEntry *items;
} OccTable;

extern OccTable *occTable;

/* A kind's handler; the tables are indexed by OccEntry.kind. */
typedef void (*OccFunc)(OccEntry *);

extern OccFunc occBeginTable[];     /* begin */
extern OccFunc occEndTable[];     /* end */
extern OccFunc occForwardStartTable[];     /* forward, first frame */
extern OccFunc occForwardTable[];     /* forward */
extern OccFunc occBackwardStartTable[];     /* backward, first frame */
extern OccFunc occBackwardTable[];     /* backward */

OccEntry *OccFindById(s32 id);
void OccWake(s16 index);

#endif
