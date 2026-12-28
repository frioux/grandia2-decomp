/* Parked: score 500. Only the turn-toward-heading block differs (the disc masks each branch before one store). */
#include "common.h"

typedef struct  {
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
extern s32 D_00165CB8[];
extern f32 D_16D7F8[];
extern s32 BtlPathAvoidHeading();
extern void PtclBtlDustSpawn(s32, Actor0012A0C8 *, f32, f32);
extern void ActorPushApart(Actor0012A0C8 *, f32 *, f32 *);
extern void BtlUnitMoveClamped(Actor0012A0C8 *, f32, f32);

s32 BtlUnitMoveToward(Actor0012A0C8 *actor, f32 *target, s32 flags, f32 speed, f32 near) {
    f32 push[2];
    f32 away;
    s32 heading;
    s32 turn;
    s32 rel;
    s32 temp_new;
    if (near < (speed * 0.5f)) {
        near = speed * 0.6f;
    }
    (*((void (**)(void)) 0x10087C))();
    heading = BtlPathAvoidHeading(actor, target, flags);
    if (heading > 0x3FFFF) {
        (*((void (**)(void)) 0x10080C))();
        return 1;
    }
    turn = ((s32) (D_00165CB8[actor->id] * speed)) + 0x100;
    if (heading > 0xFFFF) {
        heading -= 0x1F40;
    }
    away = (*((f32 (**)(f32)) 0x100A4C))(((target[0] - actor->x) * (target[0] - actor->x)) + ((target[2] - actor->z) * (target[2] - actor->z)));
    if (away < (near + 100.0f)) {
        turn = turn + ((0x4000 - turn) * ((100.0f - (away - near)) * 0.01f));
    }
    heading = (heading - actor->angle) & 0xFFFF;
    temp_new = actor->angle - turn;
    if (heading <= 0x7FFF) {
        if (heading < turn) {
            actor->angle = (actor->angle + heading) & 0xFFFF;
        } else {
            actor->angle = (actor->angle + turn) & 0xFFFF;
        }
    } else {
        if ((0x10000 - turn) < heading) {
            actor->angle = (actor->angle + heading) & 0xFFFF;
        } else {
            actor->angle = temp_new & 0xFFFF;
        }
    }
    if ((!(actor->flags & 2)) && (actor->y <= 0.0f)) {
        f32 *step = &D_16D7F8[actor->id];
        *step -= speed;
        if ((*step) < 0.0f) {
            if (actor->flags2 & 1) {
                PtclBtlDustSpawn(0x81, actor, actor->x, actor->z);
                *step = 100.0f;
            } else {
                PtclBtlDustSpawn(1, (void *) 0, actor->x, actor->z);
                *step = 66.6f;
            }
        }
    }
    push[0] = (push[1] = 0.0f);
    if (flags & 2) {
        ActorPushApart(actor, &push[0], &push[1]);
    }
    if (flags & 1) {
        BtlUnitMoveClamped(actor, (speed * (*((f32 (**)(s32)) 0x100A44))(actor->angle)) + push[0], (speed * (*((f32 (**)(s32)) 0x100598))(actor->angle)) + push[1]);
    } else {
        actor->x += (speed * (*((f32 (**)(s32)) 0x100A44))(actor->angle)) + push[0];
        actor->z += (speed * (*((f32 (**)(s32)) 0x100598))(actor->angle)) + push[1];
    }
    (*((void (**)(void)) 0x10080C))();
    away = (*((f32 (**)(f32)) 0x100A4C))(((target[0] - actor->x) * (target[0] - actor->x)) + ((target[2] - actor->z) * (target[2] - actor->z)));
    if (away <= near) {
        return 1;
    }
    return 0;
}
