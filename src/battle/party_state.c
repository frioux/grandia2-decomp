/* A party member's turn: the states that wait, approach and attack. */
#include "common.h"
#include "btl_actor.h"
#include "btl_motion.h"
#include "slots.h"

typedef struct {
    u8 unk0[0xE8];
    void (*routine)(void);
    void (*previous)(void);
} ScriptedObject;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    s32 character;
    u8 unk4[0x34];
    Motion *motion;
    Motion *approach;
    u8 unk40[0x30];
    void *motionEvents;
    void *approachEvents;
} ActorData;

typedef struct {
    f32 wait;
    f32 chance;
    s32 cooldown;
} Surprise;

extern void ActionPartyVictoryFollow(void);
extern void ActionPartyVictory(void);
extern void ActionPartyEscape(void);
extern void ActionPartyEscapeFollow(void);
extern void BtlChrStateHitRecover(void);
extern void BtlChrStateHitBlocked(void);
extern void BtlChrStateHitLight(void);
extern void BtlChrStateHitHeavy(void);
extern void BtlChrStateKo(void);
extern void BtlChrStateEvade(void);
extern void BtlChrStateHitGuard(void);
extern void BtlChrStateDefend(void);
extern void ActionPartyUseItem(void);
extern void ActionPartyCombo(void);
extern void ActionPartyCritical(void);
extern void BtlChrStateItem(void);
extern void BtlChrStateMagic(void);
extern void BtlChrStateSpecialCast(void);
extern Actor btlUnits[];
extern s32 btlEnemiesLeft;
extern s32 btlPartyLeft;
extern s32 btlRageDisabled;
extern s32 btlActingUnit;
extern Surprise btlChar3Gauge;
extern f32 btlAverageSpeed;
extern void BtlUnitSetState(Actor *, s32);
extern void BtlSchedActStart(Actor *actor);
extern s32 AiPickTarget(Actor *, s32, s32);
extern s32 BtlUnitMoveToward(Actor *, ActorVec *, s32, f32, f32);
extern s32 BtlUnitMoveDir(Actor *, s32, s32, f32);
extern s32 BtlUnitTurnToTarget(Actor *);
extern void AiPartyChooseCommand(Actor *actor);
extern void BtlCmdMenuOpen(Actor *);

void BtlChrStateNone(void);
void ActionApproach(Actor *actor);
void BtlChrStateCommand(Actor *actor);

/* Chooses the routine an object runs from a command number. */
void BtlChrStateSetHandler(ScriptedObject *object, s32 command) {
    switch (command) {
    case 0x2:
        object->routine = BtlChrStateKo;
        return;
    case 0x40:
        object->routine = BtlChrStateHitRecover;
        return;
    case 0x41:
        object->routine = BtlChrStateHitLight;
        return;
    case 0x42:
        object->routine = BtlChrStateHitHeavy;
        return;
    case 0x43:
        object->routine = BtlChrStateHitGuard;
        return;
    case 0x44:
        object->routine = BtlChrStateEvade;
        return;
    case 0x45:
        object->routine = BtlChrStateHitBlocked;
        return;
    case 0x7F:
        object->routine = object->previous;
        return;
    case 0x80:
        object->routine = ActionApproach;
        return;
    case 0x81:
        object->routine = BtlChrStateCommand;
        return;
    case 0x82:
        object->routine = ActionPartyVictoryFollow;
        return;
    case 0x83:
        object->routine = ActionPartyVictory;
        return;
    case 0x84:
        object->routine = BtlChrStateDefend;
        return;
    case 0x85:
        object->routine = ActionPartyCombo;
        return;
    case 0x86:
        object->routine = ActionPartyCritical;
        return;
    case 0x87:
        object->routine = ActionPartyUseItem;
        return;
    case 0x88:
        object->routine = ActionPartyEscape;
        return;
    case 0x89:
        object->routine = ActionPartyEscapeFollow;
        return;
    case 0xA0:
        object->routine = BtlChrStateMagic;
        return;
    case 0xA1:
        object->routine = BtlChrStateSpecialCast;
        return;
    case 0xA3:
        object->routine = BtlChrStateItem;
        return;
    default:
        object->routine = BtlChrStateNone;
        return;
    }
}

void BtlChrStateNone(void) {
}

/* Closes on the target, then readies the blow. */
void ActionApproach(Actor *actor) {
    Actor *target = &btlUnits[actor->target];
    ActorData *data = ((ActorData *)actor->data);
    f32 dx;
    f32 dz;

    if (btlEnemiesLeft <= 0) {
        actor->goal = actor->position;
        BtlUnitSetState(actor, 0x83);
        return;
    }
    if (btlRageDisabled == 0 && data->character == 3 && btlChar3Gauge.chance > 0.0f) {
        if (btlChar3Gauge.cooldown <= 0 && syRand() * (1.0f / 32768.0f) <= btlChar3Gauge.chance) {
            BtlSchedActStart(actor);
            actor->halted = 0;
            btlChar3Gauge.cooldown = 0x4B0;
            actor->charge = 0.0f;
            actor->delay = 0.0f;
            actor->sheet.sp = actor->sheet.maxSp;
            BtlUnitSetState(actor, 0xA6);
            return;
        }
        btlChar3Gauge.chance = 0.0f;
    }
    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            actor->rate = ((f32)actor->sheet.agility / btlAverageSpeed) / ((f32)btlPartyLeft * 60.0f + 240.0f);
            if (actor->target < 4 || target->life < 0x40) {
                actor->target = AiPickTarget(actor, 0, 0x1004);
                target = &btlUnits[actor->target];
            }
            dx = actor->position.x - actor->goal.x;
            dz = actor->position.z - actor->goal.z;
            if (njSqrt(dx * dx + dz * dz) < 10.0f) {
                actor->step = 0;
                actor->state++;
                return;
            }
            SET_MOTION(actor, data->approach, data->approachEvents, 0.0f);
            actor->step++;
        case 1:
            actor->timer--;
            if (!(actor->charge <= 0.0f) && actor->timer > 0) {
                if (!BtlUnitMoveToward(actor, &actor->goal, 3, actor->sheet.moveSpeed * 9.6f * (btlActingUnit == 0xC ? actor->sheet.paceScale : 0.01f), 10.0f)) {
                    return;
                }
            }
            if (actor->target != actor->index) {
                actor->angle = (s32)(atan2f(target->position.x - actor->position.x, target->position.z - actor->position.z) * 65536.0 / 6.283184);
            }
            actor->step = 0;
            actor->state++;
            break;
        }
    case 1:
        switch (actor->step) {
        case 0:
            SET_MOTION(actor, data->motion, data->motionEvents, 0.0f);
            actor->rate = ((f32)actor->sheet.agility / btlAverageSpeed) / ((f32)btlPartyLeft * 60.0f + 240.0f);
            actor->step++;
            actor->time = 0;
        case 1:
            if (actor->time < 0x20) {
                BtlUnitMoveDir(actor, 0, 3, 0.0f);
            }
            BtlUnitTurnToTarget(actor);
            if (actor->charge <= 0.0f) {
                actor->goal = actor->position;
                actor->charge = 1.0f;
                actor->timer = actor->sheet.patience;
                actor->turnPhase = 2;
                actor->rate = 0.0f;
                actor->flags &= ~0x10;
                AiPartyChooseCommand(actor);
                if (data->character == 3) {
                    switch (actor->life) {
                    case 0x84:
                        btlChar3Gauge.wait += syRand() * (1.0f / 32768.0f) * 3.0f + 2.0f;
                        break;
                    case 0x85:
                    case 0x86:
                        btlChar3Gauge.wait += syRand() * (1.0f / 32768.0f) * 2.0f + 1.0f;
                        break;
                    }
                }
            }
            break;
        }
        break;
    }
}

/* A party member's entrance: its third motion once, then the fourth over and over. */
void BtlChrStateCommand(Actor *actor) {
    MemberData *data = actor->data;

    switch (actor->state) {
    case 0:
        BtlUnitTurnToTarget(actor);
        if (actor->step == 0) {
            BtlCmdMenuOpen(actor);
            actor->step++;
            SET_MOTION(actor, data->motions[2], data->events[2], 0.0f);
            actor->last = actor->end;
            actor->nextEvents = NULL;
        } else if (actor->frame == actor->last) {
            if (actor->motion == data->motions[2]) {
                SET_MOTION(actor, data->motions[3], data->events[3], 0.0f);
            }
        }
        break;
    }
}
