#include "common.h"
#include "btl_actor.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 z;
    s32 unk8;
    s32 unkC;
} Point;

extern Actor btlUnits[];
extern s32 gSpecialBattle;
extern s32 func_00158A78(Actor *);
extern s32 func_0012A490(Actor *);
extern void func_0012E220(Actor *, f32);
extern void func_0010C1B0(Actor *);
extern s32 KeyListFind(Actor *, s32, s32);
extern s32 func_0010C748(Actor *);
extern void UnitHitReaction(Actor *, s32, s32, f32);
extern void func_0011CE28(Actor *, Actor *, s32);
extern void func_0010C988(Point *, s32);
extern void func_0011A2C8(Actor *, s32);

/* A party member's skill used at close range: run up, strike, step back. */
void func_00158D30(Actor *actor) {
    MemberData *data = actor->data;
    Actor *target = &btlUnits[actor->target];
    Point point;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            if (!func_00158A78(actor)) {
                return;
            }
            SET_MOTION_SHAPE(actor, data->motions[1], data->shapes[1], data->events[1], 0.0f);
            actor->step++;
        case 1:
            if (func_0012A490(actor)) {
                actor->step++;
            }
            if (--actor->timer <= 0) {
                func_0012E220(actor, data->skills[actor->skill].wait * 0.0001f);
            }
            break;
        case 2:
            actor->flags |= 1;
            SET_MOTION_SHAPE(actor, data->motions[3], data->shapes[3], data->events[3], 0.0f);
            actor->last = actor->end;
            actor->nextEvents = NULL;
            actor->step++;
        case 3:
            func_0010C1B0(actor);
            if (KeyListFind(actor, 3, 0) && func_0010C748(actor)) {
                Skill *skill = &data->skills[actor->skill];
                s32 angle = ANGLE(actor->position.x - target->position.x, actor->position.z - target->position.z);

                if (skill->strength > 0) {
                    UnitHitReaction(target, angle, ((skill->element + 1) << 8) | 3, 0.0f);
                } else {
                    UnitHitReaction(target, angle, 3, 0.0f);
                }
            }
            if (KeyListFind(actor, 1, 0)) {
                if (func_0010C748(actor)) {
                    func_0011CE28(actor, target,
                        ANGLE(actor->position.x - target->position.x, actor->position.z - target->position.z));
                }
                actor->flags &= 0xFFFFFFFE;
                actor->state++;
                actor->step = 0;
                actor->unkC0 = 1;
                actor->charge = data->skills[actor->skill].wait * 0.0001f;
                actor->step = 1;
            }
            break;
        }
        break;
    case 1:
        if (actor->step == 0 || actor->frame == actor->last) {
            if (gSpecialBattle <= 100) {
                func_0010C988(&point, 1);
                actor->goal.x = point.x;
                actor->goal.z = point.z;
            }
            func_0011A2C8(actor, 0x80);
        }
        break;
    }
}
