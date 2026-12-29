/* Walking: to a place round the units in the way, up to a target, in a
 * direction; and what the debug menu draws of it. */
#pragma oldas
#include "common.h"
#include "slots.h"
#include "btl_dbg.h"
#include "btl_draw.h"
#include "btl_fx.h"
#include "btl_move.h"
#include "btl_pad.h"
#include "btl_tables.h"
#include "btl_unit.h"
#include "btl_util.h"

#define NEAREST_NONE 20

/* a circle to draw: the reach of an attack */
typedef struct {
    u32 color;              /* fades; below 0x1000000: free */
    f32 x, z;
    f32 radius;
} AreaMark;

/* PathSearch.blocks */
#define BLOCK_NO 0          /* not in the way, or already looked at */
#define BLOCK_MAYBE 1
#define BLOCK_TOUCHES 2     /* the unit stands against it */

typedef struct {
    u8 blocks[BATTLE_UNITS];
    u8 unkC[8];
} PathBlocks;

/* a unit's way to a place */
typedef struct {
    PathBlocks now;
    PathBlocks start;       /* +0x14: as it was for the first side */
    f32 x, z;               /* +0x28: the unit */
    f32 radius;
    s32 angle;              /* +0x34: straight to the place */
    s32 left;               /* +0x38: how far to turn from it to pass on either side */
    s32 right;
} PathSearch;

extern f32 btlUnitDustDistance[BATTLE_UNITS]; /* to walk until the next dust */
extern AreaMark btlAttackAreaMarks[BATTLE_UNITS];
extern ActorVec btlUnitPositions[];

/* the position of a unit: this array begins with the first one's */
#define UNIT_POSITION(unit) ((ActorVec *)((u8 *)btlUnitPositions + (unit) * sizeof(Actor)))

#define DISTANCE(ax, az, bx, bz) njSqrt(((ax) - (bx)) * ((ax) - (bx)) + ((az) - (bz)) * ((az) - (bz)))

void BtlUnitMoveStateInit(void) {
    f32 *distance = btlUnitDustDistance;
    s32 i;

    for (i = 0; i < BATTLE_UNITS; i++) {
        *distance++ = 66.6f;
    }
    for (i = 0; i < BATTLE_UNITS; i++) {
        btlAttackAreaMarks[i].color = 0;
    }
    for (i = 0; i < BATTLE_UNITS; i++) {
        btlUnitTurnRate[i] = 0x80;
    }
}

/* nothing calls it */
s32 func_00129050(void) {
    return 0;
}

/* Moves a unit, but not out of the arena. */
void BtlUnitMoveClamped(Actor *unit, f32 dx, f32 dz) {
    f32 x = unit->position.x + dx;
    f32 z = unit->position.z + dz;
    f32 over;
    s32 angle;

    unit->position.x = x;
    unit->position.z = z;
    over = njSqrt(x * x + z * z) + unit->radius - ARENA_RADIUS;
    if (over > 0.0f) {
        angle = ANGLE(unit->position.x, unit->position.z);
        unit->position.x -= njSin(angle) * over;
        unit->position.z -= njCos(angle) * over;
    }
}

/* The debug menu's page that switches BtlPathDebugDraw on. */
void DbgBtlFieldPage(void) {
    if (btlDebugPadPressed & (PAD_LEFT | PAD_RIGHT)) {
        btlFlags ^= BTL_SHOW_PATHS;
    }
    njPrint(AT(1, 7), STR_00167B98);
    DbgBtlPrintCursor(2, btlDebugCursor + 9);
    njPrint(AT(4, 9), STR_00167BA8);
    njPrint(AT(9, 9), (btlFlags & BTL_SHOW_PATHS) ? STR_00167BB0 : STR_00167BB8);
}

/* Draws the arena's wall, a cylinder around each unit, and the reaches of the
 * last attacks. */
void BtlPathDebugDraw(void) {
    NJS_POINT3COL wall;
    NJS_POINT3COL circle;
    BtlColorVertex ring[34];
    Actor *unit;
    AreaMark *mark;
    f32 x;
    f32 z;
    s32 angle;
    s32 sides;
    s32 i;
    s32 j;
    s32 step;
    s32 turn;
    s32 k;
    s32 m;

    BtlSortListAlloc12(&wall, 4);
    for (i = 0; i < 4; i++) {
        wall.col[i].color = 0x40F00000;
    }
    wall.p[0].y = wall.p[2].y = 0.0f;
    wall.p[1].y = wall.p[3].y = 100.0f;
    for (i = 0; i < 32; i++) {
        wall.p[0].x = wall.p[1].x = njSin(i << 11) * ARENA_RADIUS;
        wall.p[0].z = wall.p[1].z = njCos(i << 11) * ARENA_RADIUS;
        wall.p[2].x = wall.p[3].x = njSin((i + 1) << 11) * ARENA_RADIUS;
        wall.p[2].z = wall.p[3].z = njCos((i + 1) << 11) * ARENA_RADIUS;
        njDrawTriangle3D(&wall, 2, 0x62);
    }
    unit = btlUnits;
    sides = 16;
    BtlSortListFree12(&wall);
    BtlSortListAlloc12(&circle, 34);
    for (k = 0; k < (sides + 1) * 2; k++) {
        circle.col[k].color = 0x4000C000;
    }
    for (k = 0; k < BATTLE_UNITS; k++, unit++) {
        if (unit->life >= UNIT_DOWN) {
            for (j = 0; j <= sides; j++) {
                angle = (f32)(j << 16) / (f32)sides;
                x = unit->position.x + unit->radius * njSin(angle);
                circle.p[j * 2].x = circle.p[j * 2 + 1].x = x;
                z = unit->position.z + unit->radius * njCos(angle);
                circle.p[j * 2].z = circle.p[j * 2 + 1].z = z;
                circle.p[j * 2].y = 0.0f;
                circle.p[j * 2 + 1].y = 100.0f;
            }
            njDrawTriangle3D(&circle, sides * 2, 0x62);
        }
    }
    mark = btlAttackAreaMarks;
    BtlSortListFree12(&circle);
    for (k = 0; k < 17; k++) {
        ring[k * 2].y = 0.0f;
        ring[k * 2 + 1].y = 200.0f;
    }
    njDrawPolygon3DExStart(1);
    for (m = 0; m < BATTLE_UNITS; m++, mark++) {
        if (mark->color > 0xFFFFFF) {
            mark->color -= 0x2000000;
            if (mark->color == 0xF7FFFFFF) {
                mark->color = 0x80FFFFFF; /* bright for the first frames only */
            }
            for (step = 0; step < 17; step++) {
                ring[step * 2].color = ring[step * 2 + 1].color = mark->color;
                turn = (f32)(step << 16) * (1.0f / 16.0f);
                ring[step * 2].x = ring[step * 2 + 1].x = mark->x + mark->radius * njSin(turn);
                ring[step * 2].z = ring[step * 2 + 1].z = mark->z + mark->radius * njCos(turn);
            }
            njDrawPolygon3DExSetData(ring, 34);
        }
    }
    njDrawPolygon3DExEnd();
}

/* Lets BtlPathDebugDraw show a circle, in place of the oldest if need be. */
void TimedPointPush(f32 x, f32 z, f32 radius) {
    AreaMark *mark = btlAttackAreaMarks;
    s32 slot = 0;
    u32 oldest = 0xFFFFFFFF;
    s32 i;

    for (i = 0; i < BATTLE_UNITS; i++, mark++) {
        if (mark->color <= 0xFFFFFF) {
            slot = i;
            break;
        }
        if (mark->color < oldest) {
            oldest = mark->color;
            slot = i;
        }
    }
    mark = &btlAttackAreaMarks[slot];
    mark->color = 0xFFFFFFFF;
    mark->x = x;
    mark->z = z;
    mark->radius = radius;
}

/* Turns the way to one side (0 left, 1 right) until it passes a unit, and then
 * those that stand too close to it to go between. */
void BtlPathMarkBlockedSide(PathSearch *path, s32 index, s32 side) {
    Actor *unit = &btlUnits[index];
    s32 i;
    s32 angle;
    s32 half;
    s32 edge;
    Actor *other;

    if (njSqrt(unit->position.x * unit->position.x + unit->position.z * unit->position.z) + unit->radius >= ARENA_RADIUS) {
        if (side == 0) {
            path->left = 0xC000;
        } else {
            path->right = 0x4000;
        }
        return;
    }
    if (path->now.blocks[index] == BLOCK_MAYBE) {
        angle = (ANGLE(unit->position.x - path->x, unit->position.z - path->z) - path->angle) & 0xFFFF;
        half = (s32)(asinf((unit->radius + path->radius) / DISTANCE(unit->position.x, unit->position.z, path->x, path->z)) *
                     65536.0 / 6.283184) & 0xFFFF;
        if (side == 0) {
            edge = (angle + half) & 0xFFFF;
            if (edge > 0xC000) {
                return;
            }
            if (path->left < edge) {
                path->left = edge;
            }
        } else {
            edge = (angle - half) & 0xFFFF;
            if (edge < 0x4000) {
                return;
            }
            if (edge < path->right) {
                path->right = edge;
            }
        }
    }
    path->now.blocks[index] = BLOCK_NO;
    for (i = 0; i < BATTLE_UNITS; i++) {
        other = &btlUnits[i];
        if (path->now.blocks[i] != BLOCK_NO) {
            if (DISTANCE(other->position.x, other->position.z, unit->position.x, unit->position.z) <
                unit->radius + other->radius + (path->radius + path->radius)) {
                BtlPathMarkBlockedSide(path, i, side);
            }
        }
    }
}

/* The angle to walk at towards a place, going round the units in the way:
 * from 0x10000 on when there is no way round, from 0x40000 on when the place
 * is within reach. */
s32 BtlPathAvoidHeading(Actor *unit, NJS_VECTOR *target, f32 reach, s32 flags) {
    PathSearch search;
    PathSearch *path = &search;
    GroundLine line;
    GroundCrossing crossing;
    GroundCircle circle;
    Actor *other;
    f32 best;
    s32 nearest = NEAREST_NONE;
    s32 i;
    s32 hits;
    s32 toLeft;
    s32 toRight;
    s32 value;

    path->angle = ANGLE(target->x - unit->position.x, target->z - unit->position.z) & 0xFFFF;
    if (DISTANCE(target->x, target->z, unit->position.x, unit->position.z) <= reach) {
        return path->angle + 0x40000;
    }
    path->x = unit->position.x;
    path->z = unit->position.z;
    path->radius = unit->radius;
    path->right = 0x10000;
    path->left = 0;
    {
        u8 *block = path->now.blocks;

        value = (flags >> 1) & 1;
        for (i = 0; i < BATTLE_UNITS; i++) {
            *block++ = value;
        }
        value = 0;
        for (i = 0; i < 8; i++) {
            *block++ = value;
        }
    }
    path->now.blocks[unit->index] = BLOCK_NO;
    line.x0 = path->x;
    line.z0 = path->z;
    line.x1 = target->x;
    line.z1 = target->z;
    best = 99999.9f;
    for (i = 0, other = btlUnits; i < BATTLE_UNITS; i++, other++) {
        if (other->life >= UNIT_DOWN && !(other->options & 4) && path->now.blocks[i] != BLOCK_NO) {
            if (DISTANCE(other->position.x, other->position.z, path->x, path->z) <= other->radius + path->radius) {
                path->now.blocks[i] = BLOCK_TOUCHES;
            }
            circle.x = other->position.x;
            circle.z = other->position.z;
            circle.radius = other->radius + path->radius;
            hits = BtlCircleSegIntersect(&crossing, &circle, &line);
            if (hits == 1) {
                path->now.blocks[i] = BLOCK_NO; /* the unit walks away from it */
            } else if (hits > 0) {
                if (hits < 4) {
                    if (DISTANCE(crossing.near.x, crossing.near.z, target->x, target->z) <= reach) {
                        path->now.blocks[i] = BLOCK_NO;
                    } else if (DISTANCE(crossing.near.x, crossing.near.z, path->x, path->z) < best) {
                        nearest = i;
                        best = DISTANCE(crossing.near.x, crossing.near.z, path->x, path->z);
                    }
                }
            }
        } else {
            path->now.blocks[i] = BLOCK_NO;
        }
    }
    if (nearest >= NEAREST_NONE) {
        return path->angle;
    }
    {
        u8 *from = (u8 *)&path->now;
        u8 *to = (u8 *)&path->start;

        for (i = 0; i < (s32)sizeof(PathBlocks); i++) {
            *to++ = *from++;
        }
    }
    if (nearest < BATTLE_UNITS) {
        BtlPathMarkBlockedSide(path, nearest, 0);
    }
    {
        u8 *from = (u8 *)&path->start;
        u8 *to = (u8 *)&path->now;

        for (i = 0; i < (s32)sizeof(PathBlocks); i++) {
            *to++ = *from++;
        }
    }
    if (nearest < BATTLE_UNITS) {
        BtlPathMarkBlockedSide(path, nearest, 1);
    }
    if (path->left > 0x8000) {
        if (path->right <= 0x7FFF) {
            return path->angle + 0x10000;
        }
        return (path->angle + path->right - 0x1000) & 0xFFFF;
    }
    if (path->right <= 0x7FFF) {
        return (path->angle + path->left + 0x1000) & 0xFFFF;
    }
    /* both ways are open: near the wall the shorter one, elsewhere the one it
     * faces more */
    if (njSqrt(unit->position.x * unit->position.x + unit->position.z * unit->position.z) + unit->radius > 810.0f) {
        if (path->left < 0x10000 - path->right) {
            return (path->angle + path->left + 0x1000) & 0xFFFF;
        }
        return (path->angle + path->right - 0x1000) & 0xFFFF;
    }
    toLeft = (path->angle + path->left - unit->angle) & 0xFFFF;
    if (toLeft > 0x8000) {
        toLeft = 0x10000 - toLeft;
    }
    toRight = (path->angle + path->right - unit->angle) & 0xFFFF;
    if (toRight > 0x8000) {
        toRight = 0x10000 - toRight;
    }
    if (toLeft < toRight) {
        return (path->angle + path->left + 0x1000) & 0xFFFF;
    }
    return (path->angle + path->right - 0x1000) & 0xFFFF;
}

/* The push on a unit from the others that overlap it. */
void ActorPushApart(Actor *unit, f32 *pushX, f32 *pushZ) {
    Actor *other = btlUnits;
    s32 i;

    *pushX = *pushZ = 0.0f;
    for (i = 0; i < BATTLE_UNITS; i++, other++) {
        if (other->life >= UNIT_DOWN && !(other->options & 4) && unit->index != other->index) {
            f32 dx = unit->position.x - other->position.x;
            f32 dz = unit->position.z - other->position.z;
            f32 distance = njSqrt(dx * dx + dz * dz) - 10.0f;

            if (distance < other->radius + unit->radius) {
                if (distance <= 0.0f) {
                    *pushZ += 4.0f;
                } else {
                    *pushX += (unit->position.x - other->position.x) / distance * 4.0f;
                    *pushZ += (unit->position.z - other->position.z) / distance * 4.0f;
                }
            }
        }
    }
}

s32 BtlUnitMoveToward(Actor *unit, NJS_VECTOR *target, s32 flags, f32 speed, f32 near) {
    f32 push[2];
    f32 away;
    s32 heading;
    s32 turn;
    s32 rest;
    s32 angle;

    if (near < speed * 0.5f) {
        near = speed * 0.6f;
    }
    njPushMatrixEx();
    heading = BtlPathAvoidHeading(unit, target, near, flags);
    if (heading > 0x3FFFF) {
        njPopMatrixEx();
        return 1;
    }
    turn = (s32)(btlUnitTurnRate[unit->index] * speed) + 0x100;
    if (heading > 0xFFFF) {
        heading -= 8000;
    }
    away = DISTANCE(target->x, target->z, unit->position.x, unit->position.z);
    if (away < near + 100.0f) {
        turn = turn + (0x4000 - turn) * ((100.0f - (away - near)) * 0.01f);
    }
    rest = heading - unit->angle;
    heading = rest & 0xFFFF;
    angle = unit->angle;
    if (heading < 0x8000) {
        if (heading < turn) {
            unit->angle = (angle + heading) & 0xFFFF;
        } else {
            unit->angle = (angle + turn) & 0xFFFF;
        }
    } else {
        rest = 0x10000;
        if (heading > rest - turn) {
            unit->angle = (angle + heading) & 0xFFFF;
        } else {
            unit->angle = (u16)(angle - turn);
        }
    }
    if (!(unit->flags & 2) && unit->position.y <= 0.0f) {
        f32 *distance = &btlUnitDustDistance[unit->index];

        *distance -= speed;
        if (*distance < 0.0f) {
            if (unit->options & 1) {
                PtclBtlDustSpawn(DUST_SPRAY, unit, unit->position.x, unit->position.z);
                *distance = 100.0f;
            } else {
                PtclBtlDustSpawn(DUST_PUFF, NULL, unit->position.x, unit->position.z);
                *distance = 66.6f;
            }
        }
    }
    push[0] = push[1] = 0.0f;
    if (flags & MOVE_ROUND_UNITS) {
        ActorPushApart(unit, &push[0], &push[1]);
    }
    if (flags & MOVE_IN_ARENA) {
        BtlUnitMoveClamped(unit, speed * njSin(unit->angle) + push[0], speed * njCos(unit->angle) + push[1]);
    } else {
        unit->position.x += speed * njSin(unit->angle) + push[0];
        unit->position.z += speed * njCos(unit->angle) + push[1];
    }
    njPopMatrixEx();
    away = DISTANCE(target->x, target->z, unit->position.x, unit->position.z);
    if (away <= near) {
        return 1;
    }
    return 0;
}

/* Walks a unit up to its target, as far as its attack reaches. */
s32 BtlUnitApproachTarget(Actor *unit) {
    s32 target = unit->target;
    ActorVec *at = UNIT_POSITION(target);
    f32 speed;
    f32 reach;

    speed = unit->sheet.moveSpeed * 9.6f * (btlActingUnit == NO_UNIT ? unit->sheet.paceScale : 0.01f);
    reach = unit->radius + btlUnits[target].radius;
    if (unit->index < PARTY_UNITS) {
        ChrParam *param = &btlChrParams[MEMBER(unit)->character - 1];

        if (unit->life == UNIT_CRITICAL) {
            reach += param->skillReach;
        } else {
            reach += param->reach;
        }
    } else {
        reach += (ENEMY(unit)->skills + unit->skill)->reach;
    }
    return BtlUnitMoveToward(unit, at, MOVE_IN_ARENA | MOVE_ROUND_UNITS, speed, reach);
}

/* Walks a unit one step in a direction. */
void BtlUnitMoveDir(Actor *unit, s32 angle, s32 flags, f32 speed) {
    f32 push[2];

    njPushMatrixEx();
    if (!(unit->flags & 2) && unit->position.y <= 0.0f) {
        f32 *distance = &btlUnitDustDistance[unit->index];

        if ((*distance -= speed) < 0.0f) {
            if (unit->options & 1) {
                PtclBtlDustSpawn(DUST_SPRAY, unit, unit->position.x, unit->position.z);
                *distance = 100.0f;
            } else {
                PtclBtlDustSpawn(DUST_PUFF, NULL, unit->position.x, unit->position.z);
                *distance = 66.6f;
            }
        }
    }
    push[0] = push[1] = 0.0f;
    if (flags & MOVE_ROUND_UNITS) {
        ActorPushApart(unit, &push[0], &push[1]);
    }
    if (flags & MOVE_IN_ARENA) {
        BtlUnitMoveClamped(unit, speed * njSin(angle) + push[0], speed * njCos(angle) + push[1]);
    } else {
        unit->position.x += speed * njSin(angle) + push[0];
        unit->position.z += speed * njCos(angle) + push[1];
    }
    njPopMatrixEx();
}

/* Draws a square for every unit on a map: the party green, the enemies red. */
void DbgBtlDrawUnitMap(f32 x, f32 y, f32 scale) {
    NJS_POINT2COL square;
    Actor *unit;
    s32 i;

    BtlSortListAlloc(&square, 4);
    for (i = 0, unit = btlUnits; i < BATTLE_UNITS; i++, unit++) {
        if (unit->life >= UNIT_DOWN) {
            if (i < PARTY_UNITS) {
                square.col[0].color = square.col[1].color = square.col[2].color = square.col[3].color = 0xC000F000;
            } else {
                square.col[0].color = square.col[1].color = square.col[2].color = square.col[3].color = 0xC0F00000;
            }
            square.p[0].x = square.p[3].x = unit->position.x * scale + x;
            square.p[0].y = (unit->position.z + unit->radius) * scale + y;
            square.p[3].y = (unit->position.z - unit->radius) * scale + y;
            square.p[1].x = (unit->position.x + unit->radius) * scale + x;
            square.p[2].x = (unit->position.x - unit->radius) * scale + x;
            square.p[1].y = square.p[2].y = unit->position.z * scale + y;
            BtlDrawTriangle2D(&square, 2, -2.8f, 0x62);
        }
    }
    BtlSortListFree(&square);
}
