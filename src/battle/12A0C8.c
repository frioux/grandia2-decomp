#include "common.h"
#include "slots.h"

typedef struct {
    s32 id;
    u8 pad4[0x5C];
    u32 flags;
    u32 flags2;
    u8 pad68[0x18];
    f32 x;
    f32 y;
    f32 z;
    u8 pad8C[0x1C];
    s32 angle;
} Actor0012A0C8;
extern s32 btlUnitTurnRate[];
extern f32 btlUnitDustDistance[];
extern void PtclBtlDustSpawn(s32, Actor0012A0C8 *, f32, f32);
extern void BtlUnitPushApart(Actor0012A0C8 *, f32 *, f32 *);
extern void BtlUnitMoveClamped(Actor0012A0C8 *, f32, f32);

extern s32 BtlPathAvoidHeading(Actor0012A0C8 *unit, f32 *target, f32 reach, s32 mode);

s32 BtlUnitMoveToward(Actor0012A0C8 *actor, f32 *target, s32 flags, f32 speed, f32 near) {
    f32 push[2];
    f32 away;
    s32 heading;
    s32 turn;
    s32 rel;
    s32 angle;
    if (near < (speed * 0.5f)) {
        near = speed * 0.6f;
    }
    njPushMatrixEx();
    heading = BtlPathAvoidHeading(actor, target, near, flags);
    if (heading > 0x3FFFF) {
        njPopMatrixEx();
        return 1;
    }
    turn = ((s32)(btlUnitTurnRate[actor->id] * speed)) + 0x100;
    if (heading > 0xFFFF) {
        heading -= 0x1F40;
    }
    away = njSqrt(((target[0] - actor->x) * (target[0] - actor->x)) + ((target[2] - actor->z) * (target[2] - actor->z)));
    if (away < (near + 100.0f)) {
        turn = turn + ((0x4000 - turn) * ((100.0f - (away - near)) * 0.01f));
    }
    rel = heading - actor->angle;
    heading = rel & 0xFFFF;
    angle = actor->angle;
    if (heading < 0x8000) {
        if (heading < turn) {
            actor->angle = (angle + heading) & 0xFFFF;
        } else {
            actor->angle = (angle + turn) & 0xFFFF;
        }
    } else {
        rel = 0x10000;
        if (heading > rel - turn) {
            actor->angle = (angle + heading) & 0xFFFF;
        } else {
            actor->angle = (u16)(angle - turn);
        }
    }
    if ((!(actor->flags & 2)) && (actor->y <= 0.0f)) {
        f32 *step = &btlUnitDustDistance[actor->id];
        *step -= speed;
        if ((*step) < 0.0f) {
            if (actor->flags2 & 1) {
                PtclBtlDustSpawn(0x81, actor, actor->x, actor->z);
                *step = 100.0f;
            } else {
                PtclBtlDustSpawn(1, NULL, actor->x, actor->z);
                *step = 66.6f;
            }
        }
    }
    push[0] = push[1] = 0.0f;
    if (flags & 2) {
        BtlUnitPushApart(actor, &push[0], &push[1]);
    }
    if (flags & 1) {
        BtlUnitMoveClamped(actor, (speed * njSin(actor->angle)) + push[0], (speed * njCos(actor->angle)) + push[1]);
    } else {
        actor->x += (speed * njSin(actor->angle)) + push[0];
        actor->z += (speed * njCos(actor->angle)) + push[1];
    }
    njPopMatrixEx();
    away = njSqrt(((target[0] - actor->x) * (target[0] - actor->x)) + ((target[2] - actor->z) * (target[2] - actor->z)));
    if (away <= near) {
        return 1;
    }
    return 0;
}
