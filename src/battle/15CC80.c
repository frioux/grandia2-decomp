#include "common.h"
#include "btl_actor.h"

#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() (SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f)

typedef struct {
    u8 pad0[0x22];
    s16 time;
    u8 pad24[0x2C];
} Record;

extern Record *btlChrParams;
extern s32 gSpecialBattle;
extern s32 AiTryRevive(Actor *);
extern s32 AiTryHeal(Actor *, s32, f32);
extern s32 AiFindAilingAlly(s32);
extern s32 AiFindWoundedAlly(f32);
extern s32 AiTrySkill(Actor *, s32, s32);
extern s32 AiFindMostAiling(void);
extern s32 AiSelectSpell(Actor *, s32);
extern s32 AiTryOffenseSpell(Actor *, s32);
extern s32 AiPickTarget(Actor *, s32, s32);
extern void BtlUnitSetState(Actor *, s32);
extern void BtlFindOpenSpots(f32 *, s32);

void AiTacticHealer(Actor *actor) {
    f32 spot[4];
    f32 roll;
    s32 mask;

    if (AiTryRevive(actor) != 0) {
        return;
    }
    if (AiTryHeal(actor, 1, 0.6f) != 0) {
        return;
    }
    if (*((s32 *)actor->data) == 2) {
        if (AiFindAilingAlly(0x80) + AiFindWoundedAlly(0.3f) >= 0x200) {
            if (AiTrySkill(actor, 2, actor->index) != 0) {
                return;
            }
        }
    } else if (*((s32 *)actor->data) == 4 || *((s32 *)actor->data) == 7) {
        if (AiFindAilingAlly(0x7F) >= 0x200) {
            if (AiTrySkill(actor, 3, actor->index) != 0) {
                return;
            }
        }
    }
    mask = AiFindMostAiling();
    if (mask >= 0 && AiSelectSpell(actor, 0x23) != 0) {
        actor->target = mask;
        BtlUnitSetState(actor, 0xA0);
        return;
    }
    mask = AiFindAilingAlly(0x1A);
    if (mask != 0 && AiSelectSpell(actor, 0x23) != 0) {
        actor->target = mask & 0xF;
        BtlUnitSetState(actor, 0xA0);
        return;
    }
    mask = AiFindAilingAlly(5);
    if (mask != 0 && AiSelectSpell(actor, 0x21) != 0) {
        actor->target = mask & 0xF;
        BtlUnitSetState(actor, 0xA0);
        return;
    }
    mask = AiFindAilingAlly(0x60);
    if (mask != 0 && AiSelectSpell(actor, 0x22) != 0) {
        actor->target = mask & 0xF;
        BtlUnitSetState(actor, 0xA0);
        return;
    }
    if ((f32)actor->health / actor->maxHealth <= 0.3f) {
        if (Random() < 0.7f) {
            goto defend;
        }
        goto wait;
    }
    roll = Random();
    if (roll < 0.1f) {
        if (AiTryOffenseSpell(actor, 0) != 0) {
            return;
        }
    } else if (roll < 0.2f) {
        if (AiSelectSpell(actor, 0xA) != 0) {
            actor->target = AiPickTarget(actor, 0, 7);
            BtlUnitSetState(actor, 0xA0);
            return;
        }
    } else if (roll < 0.4f) {
    defend:
        actor->target = AiPickTarget(actor, 0, 4);
        BtlUnitSetState(actor, 0x84);
        return;
    } else if (roll < 0.5f) {
    wait:
        if (gSpecialBattle < 101) {
            BtlFindOpenSpots(spot, 1);
            actor->goal.x = spot[0];
            actor->goal.z = spot[1];
        }
        actor->unkC0 = 1;
        actor->charge = btlChrParams[*((s32 *)actor->data) - 1].time * 0.0001f;
        actor->flags |= 0x10;
        BtlUnitSetState(actor, 0x80);
        return;
    }
    actor->target = AiPickTarget(actor, 0, 4);
    BtlUnitSetState(actor, 0x85);
}
