/* Walking (src/battle/unit_move.c). */
#ifndef BTL_MOVE_H
#define BTL_MOVE_H

#include "btl_actor.h"

/* the arena is round, about the origin */
#define ARENA_RADIUS 900.0f

/* `flags` of the walking functions */
#define MOVE_IN_ARENA 1
#define MOVE_ROUND_UNITS 2  /* goes round the others, and is pushed off them */

extern s32 btlUnitTurnRate[BATTLE_UNITS];

extern void BtlUnitMoveStateInit(void);
extern void BtlUnitMoveClamped(Actor *unit, f32 dx, f32 dz);
extern void BtlPathDebugDraw(void);
extern void TimedPointPush(f32 x, f32 z, f32 radius);
/* these two give 1 when the unit is within `near` */
extern s32 BtlUnitMoveToward(Actor *unit, NJS_VECTOR *target, s32 flags, f32 speed, f32 near);
extern s32 BtlUnitApproachTarget(Actor *unit);
extern void BtlUnitMoveDir(Actor *unit, s32 angle, s32 flags, f32 speed);
extern void DbgBtlDrawUnitMap(f32 x, f32 y, f32 scale);

#endif
