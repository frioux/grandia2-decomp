/* Parked: score 485. Casting a skill: the two motion resets load their arguments in another order. */
#include "common.h"
#include "slots.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec;
typedef struct  {
    f32 x;
    f32 z;
} Point;
typedef struct  {
    s32 unk0;
    u32 frames;
} Motion;
typedef struct  {
    u8 unk0[0x28];
    s16 time;
    u8 unk2A[8];
    s8 element;
    s8 strength;
    u8 unk34[8];
} Skill;
typedef struct  {
    u8 unk0[0x2C];
    Motion *start;
    u8 unk30[4];
    Motion *cast;
    u8 unk38[8];
    s32 startSound;
    u8 unk44[4];
    s32 castSound;
    u8 unk4C[8];
    s32 startArg;
    u8 unk58[4];
    s32 castArg;
    u8 unk60[0x7C];
    Skill skills[4];
} ActorData;
typedef struct  {
    u8 unk0[0x28];
    Motion *motion;
    s32 sound;
    s32 unk30;
    s32 unk34;
    f32 frame;
    f32 speed;
    f32 last;
    f32 end;
    u8 unk48[8];
    s32 state;
    s32 step;
    s32 target;
    u8 unk5C[4];
    s32 flags;
    u8 unk64[8];
    s32 timer;
    u8 unk70[4];
    s32 skill;
    u8 unk78[8];
    Vec position;
    Vec goal;
    u8 unk98[0x28];
    s32 work;
    u8 unkC4[4];
    f32 charge;
    u8 unkCC[0x54];
    ActorData *data;
    u8 unk124[0x130];
} Actor;
extern Actor btlUnits[];
extern s32 gSpecialBattle;
extern s32 BtlEnemyMoveBegin(Actor *);
extern s32 BtlUnitApproachTarget(Actor *);
extern void FxFailLabelShow(Actor *, s32, f32);
extern void BtlUnitTurnToTarget(Actor *);
extern s32 KeyListFind(Actor *, s32, s32);
extern s32 BtlUnitAttackReaches(Actor *);
extern void UnitHitReaction(Actor *, s32, s32, f32);
extern void BtlHitResolve(Actor *, Actor *, s32);
extern void BtlFindOpenSpots(Point *, s32);
extern void BtlUnitSetState(Actor *, s32);

inline static void SetMotion(Actor *actor, Motion *motion, s32 flags, s32 sound, f32 start) {
    u32 frames = motion->frames;
    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->motion = motion;
    actor->unk34 = flags;
    actor->unk30 = flags;
    actor->sound = sound;
    actor->last = start;
    actor->frame = start;
    actor->end = ((f32) frames) - 1.0f;
}

void ActionEnemyMeleeMove(Actor *actor) {
    Actor *target = &btlUnits[actor->target];
    ActorData *data = actor->data;
    Point point;
    switch (actor->state) {
        case 0:
            switch (actor->step) {
            case 0:
                if (BtlEnemyMoveBegin(actor) == 0) {
                break;
            }
                {
                    s32 arg3 = data->startSound;

                    SetMotion(actor, data->start, data->startArg, arg3, 0.0f);
                }
                actor->step++;
            case 1:
                if (BtlUnitApproachTarget(actor) != 0) {
                actor->step++;
            }
                if ((--actor->timer) <= 0) {
                FxFailLabelShow(actor, 0x1, data->skills[actor->skill].time * 0.0001f);
            }
                break;
            case 2:
                actor->flags |= 1;
                actor->last = actor->end;
                SetMotion(actor, data->cast, data->castArg, data->castSound, 0.0f);
                actor->step++;
                actor->unk34 = 0;
            case 3:
                BtlUnitTurnToTarget(actor);
                if ((KeyListFind(actor, 3, 0) != 0) && (BtlUnitAttackReaches(actor) != 0)) {
                Skill *skill = &data->skills[actor->skill];
                s32 angle = (s32) ((atan2f(actor->position.x - target->position.x, actor->position.z - target->position.z) * 65536.0) / 6.283184);
                if (skill->strength > 0) {
                    UnitHitReaction(target, angle, ((skill->element + 1) << 8) | 3, 0.0f);
                } else {
                    UnitHitReaction(target, angle, 3, 0.0f);
                }
            }
                if (KeyListFind(actor, 1, 0) != 0) {
                if (BtlUnitAttackReaches(actor) != 0) {
                    BtlHitResolve(actor, target, (s32) ((atan2f(actor->position.x - target->position.x, actor->position.z - target->position.z) * 65536.0) / 6.283184));
                }
                actor->flags &= 0xFFFFFFFE;
                actor->state++;
                actor->work = 1;
                actor->charge = data->skills[actor->skill].time * 0.0001f;
                actor->step = 1;
            }
                break;
        }
            break;
        case 1:
            if ((actor->step == 0) || (actor->frame == actor->last)) {
            if (gSpecialBattle < 0x65) {
                BtlFindOpenSpots(&point, 1);
                actor->goal.x = point.x;
                actor->goal.z = point.z;
            }
            BtlUnitSetState(actor, 0x80);
        }
            break;
    }
}
