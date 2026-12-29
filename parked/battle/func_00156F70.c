/* Parked: score 1780. Runs up and strikes in a chain; the actor and its target are held in each other's registers. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct  {
    s32 unk0;
    u32 frames;
} Motion;
typedef struct  {
    s32 index;
    s32 frames;
} Unused;
typedef struct  {
    u8 unk0[0x12];
    s16 sp;
    s16 mp;
    u8 unk16[1];
    u8 unk17[7];
    u8 next;
    u8 unk1F[0x1D];
} Skill;
typedef struct  {
    s32 character;
    u8 unk4[0x24];
    Motion *motion;
    Motion *approach;
    u8 unk30[0xC];
    s32 sound;
    s32 approachSound;
    u8 unk44[0xC];
    s32 motionFlags;
    s32 approachFlags;
    u8 unk58[0x84];
    Skill skills[1];
} ActorData;
typedef struct  {
    s32 index;
    u8 unk4[0x24];
    Motion *motion;
    s32 sound;
    s32 unk30;
    s32 unk34;
    f32 frame;
    f32 unk3C;
    f32 last;
    f32 end;
    s32 kind;
    s32 unk4C;
    s32 state;
    s32 step;
    s32 target;
    u8 unk5C[4];
    u32 flags;
    u32 flags64;
    u8 unk68[4];
    s32 timer;
    u8 unk70[4];
    s32 combo;
    u8 unk78[8];
    Vec3 position;
    Vec3 goal;
    u8 unk98[0x10];
    s32 angle;
    u8 unkAC[0x14];
    s32 charge;
    u8 unkC4[4];
    f32 pace;
    f32 speed;
    u8 unkD0[0x50];
    ActorData *data;
    u8 unk124[0x18];
    s32 sp;
    u8 unk140[4];
    s32 mp;
    u8 unk148[0x10];
    s32 quickness;
    s32 range;
    u8 unk160[0x60];
    u32 status;
    u8 unk1C4[0x3C];
    s32 delay;
    u8 unk204[0x48];
    f32 pacing;
    u8 unk250[4];
} Actor;
extern Actor btlUnits[];
extern s32 btlPartyLeft;
extern s32 btlActingUnit;
extern f32 btlAverageSpeed;
extern void BtlUnitSetState(Actor *actor, s32 command);
extern s32 AiPickTarget(Actor *actor, s32 kind, s32 flags);
extern s32 BtlUnitMoveToward(Actor *actor, Vec3 *goal, s32 flags, f32 step, f32 near);
extern void BtlUnitMoveDir(Actor *actor, s32 model, s32 flags, f32 timer);
extern s32 BtlUnitTurnToTarget(Actor *actor);
extern void BtlMotionSetTime(Actor *actor, f32 frames);
extern void AiEnemyChooseCommand(Actor *actor, s32 kind);

inline static void SetMotion(Actor *actor, Motion *motion, s32 sound, s32 flags, f32 start) {
    u32 frames = motion->frames;

    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->unk34 = flags;
    actor->sound = sound;
    actor->last = start;
    actor->motion = motion;
    actor->unk30 = flags;
    actor->frame = start;
    actor->end = ((f32) frames) - 1.0f;
}

void BtlEnemyStateWait(Actor *actor) {
    Actor *target = &btlUnits[actor->target];
    ActorData *data = actor->data;
    f32 dx;
    f32 dz;
    switch (actor->state) {
        case 0:
            switch (actor->step) {
            case 0:
                actor->speed = (((f32) actor->quickness) / btlAverageSpeed) / ((((f32) btlPartyLeft) * 60.0f) + 240.0f);
                if ((actor->target < 4) || (target->kind < 0x40)) {
                actor->target = AiPickTarget(actor, 0, 0x1004);
                target = &btlUnits[actor->target];
            }
                dx = actor->position.x - actor->goal.x;
                dz = actor->position.z - actor->goal.z;
                if (((f32 (*)(f32)) (*((s32 *) 0x100A4C)))((dx * dx) + (dz * dz)) < 10.0f) {
                actor->combo = 5;
                actor->step = 0;
                actor->state++;
                return;
            }
                {
                    Motion *arg1 = data->approach;
                    s32 arg2 = data->approachSound;
                    s32 arg3 = data->approachFlags;

                    SetMotion(actor, arg1, arg2, arg3, 0.0f);
                }
                actor->step++;
            case 1:
                actor->timer--;
                if ((!(actor->pace <= 0.0f)) && (actor->timer > 0)) {
                if (!BtlUnitMoveToward(actor, &actor->goal, 3, (actor->range * 9.6f) * ((btlActingUnit == 0xC) ? (actor->pacing) : (0.01f)), 10.0f)) {
                    return;
                }
            }
                actor->combo = 5;
                actor->angle = (s32) ((((f32 (*)(f32, f32)) (*((s32 *) 0x10190C)))(target->position.x - actor->position.x, target->position.z - actor->position.z) * 65536.0) / 6.283184);
                actor->step = 0;
                actor->state++;
                break;
        }
        case 1:
            switch (actor->step) {
            case 0: {
                s32 random;
                f32 frames;
                {
                    Motion *arg1 = data->motion;
                    s32 arg2 = data->sound;
                    s32 arg3 = data->motionFlags;

                    SetMotion(actor, arg1, arg2, arg3, 0.0f);
                }
                random = ((s32 (*)(void)) (*((s32 *) 0x101970)))();
                frames = actor->motion->frames;
                BtlMotionSetTime(actor, ((f32 (*)(f32)) (*((s32 *) 0x10193C)))((frames - 2.0f) * (random * (1.0f / 32768.0f))));
                actor->speed = (((f32) actor->quickness) / btlAverageSpeed) / ((((f32) btlPartyLeft) * 60.0f) + 240.0f);
                actor->unk4C = 0;
                actor->step++;
            }
            case 1: {
                s32 angle;
                if (actor->unk4C < 0x20) {
                    BtlUnitMoveDir(actor, 0, 3, 0.0f);
                }
                angle = actor->angle;
                if (actor->flags64 & 8) {
                    BtlUnitTurnToTarget(actor);
                } else {
                    BtlUnitTurnToTarget(actor);
                    if (actor->angle != angle) {
                        if (actor->motion != data->approach) {
                            {
                                s32 arg3 = data->approachFlags;

                                {
                                    Motion *arg1 = data->approach;
                                    s32 arg2 = data->approachSound;

                                    SetMotion(actor, arg1, arg2, arg3, 0.0f);
                                }
                            }
                        }
                    } else
                        if (actor->motion != data->motion) {
                        {
                            s32 arg3 = data->motionFlags;

                            {
                                Motion *arg1 = data->motion;
                                s32 arg2 = data->sound;

                                SetMotion(actor, arg1, arg2, arg3, 0.0f);
                            }
                        }
                    }
                }
                if (actor->pace <= 0.5f) {
                    if (actor->combo >= 5) {
                        AiEnemyChooseCommand(actor, 0);
                    }
                    if (actor->pace <= 0.0f) {
                        Skill *skill;
                        actor->goal = actor->position;
                        actor->charge = 2;
                        actor->timer = actor->delay;
                        actor->flags &= ~0x10;
                        actor->pace = 1.0f;
                        actor->speed = 0.0f;
                        skill = &data->skills[actor->combo];
                        if (((skill->sp > 0) && ((actor->sp < skill->sp) || (actor->status & 0x20))) || ((skill->mp > 0) && ((actor->mp < skill->mp) || (actor->status & 0x40)))) {
                            actor->combo = 0;
                            skill = data->skills;
                            do {
                                actor->target = AiPickTarget(actor, 2, 1);
                            }
                            while (actor->target == actor->index);
                        }
                        if (!(actor->status & 8)) {
                            switch ((s8) (skill->next - 1)) {
                                case 7:
                                case 9:
                                case 11:
                                    actor->target = actor->index;
                                    break;
                                case 0:
                                case 1:
                                case 2:
                                case 10:
                                    if (actor->target < 4) {
                                    actor->target = AiPickTarget(actor, 1, ((s8 *) skill)[0x16]);
                                }
                                    break;
                                default:
                                    if (actor->target >= 4) {
                                    actor->target = AiPickTarget(actor, 0, ((s8 *) skill)[0x16]);
                                }
                                    break;
                            }
                        }
                        BtlUnitSetState(actor, 0xA4);
                    }
                }
                break;
            }
        }
            break;
    }
}
