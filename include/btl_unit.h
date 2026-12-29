/* What the units' own code (src/battle/units.c, unit_hide.c, unit_parts.c,
 * hit.c, btl_unit_util.c) offers, and the state of the fight. */
#ifndef BTL_UNIT_H
#define BTL_UNIT_H

#include "btl_actor.h"

/* btlPhase */
#define PHASE_START 1       /* the opening */
#define PHASE_RESULT 2
#define PHASE_FIGHT 0x80
#define PHASE_WON 0x81      /* the last enemy has fallen */

extern volatile s32 btlFlags;
#define BTL_CAMERA_FREE 0x10000   /* the debug menu is hidden and moves the camera */
#define BTL_EVERY_VBLANK 0x40000  /* as many steps as vertical blanks have passed */
#define BTL_SHOW_PATHS 0x80000    /* draws where the units may walk */
#define BTL_FIXED_DAMAGE 0x100000 /* the debug menu's: no chance in damage */
#define BTL_WAIT_VBLANK 0x200000  /* a step takes at least two vertical blanks */
#define BTL_NO_DEATH 0x400000     /* who falls gets all health back */
#define BTL_FREE_MOVES 0x800000   /* points come back after an action */

extern s32 btlStartMode;        /* 0: started by itself, for tests; else for the field */
extern s32 btlAbortStatus;      /* 1: it is to end; less than 0: it failed to load */
extern s32 btlFrameCount;
extern s32 btlMovieReady;       /* a movie is over the picture */
extern s32 btlPhase;
extern s32 btlActingUnit;       /* who acts while the others stand still, or NO_UNIT */
extern s32 btlPendingFocusUnit; /* who does so next, or -1 */
extern s32 btlPartyLeft;
extern s32 btlEnemiesLeft;
extern s32 gSpecialBattle;
extern f32 btlAverageSpeed;     /* the party's agility on average */
/* the party's and the enemies' records: Actor.data points into these */
extern MemberData btlParty[4];
extern EnemyData btlEnemies[8];
extern s32 btlUnitHeldItem[4];  /* what a member has taken out to use */

extern f32 btlUnitBlend[];      /* by unit: how much light is added to it */

/* the anger of character 3, who goes wild when it is full */
typedef struct {
    f32 level;              /* 100: full */
    f32 chance;             /* of losing control at the next turn */
    s32 cooldown;           /* frames until it can happen again */
} RageGauge;

extern RageGauge btlChar3Gauge;
extern s32 btlRageDisabled;
extern s32 btlRageTimer;        /* 0: not raging */

/* the events of a motion that came up this frame, ended by a 0 key */
typedef struct {
    s32 keys[5];
    s32 values[5];          /* the address of each event's data (s16) */
} MotionEvents;

extern MotionEvents btlMotionEvents;

/* what the drawing of a model calls at certain nodes */
typedef struct {
    s32 top;                /* -1 when nothing is marked */
    void (*callback)(NJS_OBJECT *, s32);
    s32 marks[1];
} NodeHook;

extern NodeHook modelNodeHook;

/* from 0 up to 1 */
#define RANDOM() ((f32)syRand() * (1.0f / 32768.0f))

/* gauge steps a frame of a unit: across the gauge in 4 to 8 seconds */
#define TURN_RATE(unit) ((f32)(unit)->sheet.agility / btlAverageSpeed / ((f32)btlPartyLeft * 60.0f + 240.0f))

extern void BtlFormationLoad(void *pack);
extern void BtlUnitsInit(void);
extern void BtlUnitSetState(Actor *unit, s32 state);
extern void BtlSchedActStart(Actor *unit);
extern void BtlSchedActFinish(s32 unit);
extern s32 UnitMotionEventsRun(Actor *unit, s32 n);
extern void UnitTurnTick(Actor *unit);
extern void UnitDraw(Actor *unit);
extern void BtlUpdate(void);
extern void BtlDraw(void);

/* hiding parts of a model (unit_hide.c) */
extern void UnitHiddenNodesInit(void);
extern void BtlUnitPartDispToggle(s32 unit);
extern void BtlUnitPartDispClear(s32 unit);
extern void BtlUnitPartDispSet(Actor *unit, s32 count, s32 value);

/* the parts of a posed model (unit_parts.c) */
typedef struct {
    NJS_VECTOR p;
    f32 radius;             /* 0: not posed; below 0 after the last */
} PartSphere;

extern PartSphere *UnitPartPosition(s32 unit, s32 part);
extern void ModelDrawHooked(NJS_OBJECT *model);
extern void ModelMultiDrawHooked(NJS_OBJECT *model);

#endif
