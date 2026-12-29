#include "common.h"
#include "btl_actor.h"

#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() (SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f)

typedef struct {
    s8 move;
    s8 level;
    u8 unk2[2];
} Choice;

typedef struct {
    Choice choices[2];
    Choice last;
    u8 unkC[0xC];
} Counter;

extern s32 btlRageTimer[];
extern Counter *btlChrSkills;
extern s32 AiPickTarget(Actor *, s32, s32);
extern s32 AiTrySkill(Actor *, s32, s32);
extern s32 AiSelectSpell(Actor *, s32);
extern void BtlUnitSetState(Actor *, s32);

void AiTacticScripted(Actor *actor) {
    f32 roll;

    actor->target = AiPickTarget(actor, 0, 1);
    actor->command = 0;
    if (btlRageTimer[0] == 0x4B0) {
        roll = Random();
        if (roll < 0.5f) {
            AiTrySkill(actor, 2, actor->target);
        } else if (roll < 0.65f) {
            AiTrySkill(actor, 3, actor->target);
        } else if (roll < 0.8f) {
            AiTrySkill(actor, 4, actor->target);
        } else if (roll < 0.95f) {
            AiTrySkill(actor, 5, actor->target);
        }
        if (actor->command == 0) {
            actor->command = 0x65;
            actor->level = 1;
            actor->target = actor->index;
            BtlUnitSetState(actor, 0xA1);
        }
        actor->charge = 0;
        return;
    }
    roll = Random();
    if (roll < 0.45f) {
        AiTrySkill(actor, 5, actor->target);
        if (actor->command != 0) {
            return;
        }
        AiTrySkill(actor, 4, actor->target);
        if (actor->command != 0) {
            return;
        }
        AiTrySkill(actor, 3, actor->target);
        if (actor->command != 0) {
            return;
        }
    } else if (roll < 0.7f) {
        AiSelectSpell(actor, 0x1C);
        if (actor->command == 0) {
            AiSelectSpell(actor, 0x1A);
        }
        if (actor->command == 0) {
            AiSelectSpell(actor, 0x1B);
        }
        if (actor->command == 0) {
            AiSelectSpell(actor, 0x19);
        }
    } else if (roll < 0.95f) {
        AiSelectSpell(actor, 0x16);
        if (actor->command == 0) {
            AiSelectSpell(actor, 0x11);
        }
        if (actor->command == 0) {
            AiSelectSpell(actor, 0x17);
        }
        if (actor->command == 0) {
            AiSelectSpell(actor, 0x10);
        }
        if (actor->command == 0) {
            AiSelectSpell(actor, 0x15);
        }
    }
    if (actor->command != 0) {
        BtlUnitSetState(actor, 0xA0);
        return;
    }
    AiSelectSpell(actor, 7);
    if (actor->command == 0) {
        AiSelectSpell(actor, 0x25);
    }
    if (actor->command == 0) {
        AiSelectSpell(actor, 6);
    }
    if (actor->command == 0) {
        AiSelectSpell(actor, 0x24);
    }
    if (actor->command == 0) {
        AiSelectSpell(actor, 5);
    }
    if (actor->command != 0) {
        BtlUnitSetState(actor, 0xA0);
        return;
    }
    AiTrySkill(actor, 2, actor->target);
    if (actor->command != 0) {
        return;
    }
    AiTrySkill(actor, 1, actor->target);
    if (actor->command != 0) {
        return;
    }
    AiTrySkill(actor, 0, actor->target);
    if (actor->command != 0) {
        return;
    }
    AiSelectSpell(actor, 4);
    if (actor->command == 0) {
        AiSelectSpell(actor, 3);
    }
    if (actor->command == 0) {
        AiSelectSpell(actor, 2);
    }
    if (actor->command == 0) {
        AiSelectSpell(actor, 1);
    }
    if (actor->command != 0) {
        BtlUnitSetState(actor, 0xA0);
        return;
    }
    if (Random() < 0.3f && !(actor->status & 0x40) && actor->points2 > 0) {
        Choice *choice = &btlChrSkills[*((s32 *)actor->data)].last;

        if (choice->level > 0) {
            actor->command = choice->move;
            actor->level = choice->level;
            BtlUnitSetState(actor, 0xA1);
            return;
        }
    }
    actor->command = 0x65;
    actor->level = 1;
    actor->target = actor->index;
    BtlUnitSetState(actor, 0xA1);
}
