#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() (SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f)

typedef struct {
    s32 index;
    u8 pad4[0x44];
    s32 state;
    u8 pad4C[0xC];
    s32 target;
    u8 pad5C[0x1C];
    s32 move;
    u8 pad7C[0xA4];
    s32 *record;
    u8 pad124[0xE4];
    s32 stats[4];
    u8 pad218[0x254 - 0x218];
} Actor;

extern Actor btlUnits[];
extern s32 btlPartyLeft;
extern s32 AiTryRevive(Actor *);
extern s32 AiTryHeal(Actor *, s32, f32);
extern s32 AiTryDefend(Actor *);
extern s32 AiBuffShortfall(s32, s32);
extern s32 AiSelectSpell(Actor *, s32);
extern s32 AiPickBuffTarget(s32);
extern s32 AiTrySkill(Actor *, s32, s32);
extern s32 AiTryRandomSkill();
extern s32 AiUseSupportSpell(Actor *, s32);
extern s32 AiPickTarget(Actor *, s32, s32);
extern void BtlUnitSetState(Actor *, s32);

void AiTacticSupport(Actor *actor) {
    f32 score[4];
    s32 best;
    s32 found;
    s32 i;

    if (AiTryRevive(actor) != 0) {
        return;
    }
    if (AiTryHeal(actor, 0, 0.3f) != 0) {
        return;
    }
    if (AiTryDefend(actor) != 0) {
        return;
    }
    best = 0;
    score[0] = Random() * 0.5f + AiBuffShortfall(1, 0);
    score[1] = Random() * 0.5f + AiBuffShortfall(2, 0);
    score[2] = Random() * 0.5f + AiBuffShortfall(4, 0);
    score[3] = Random() * 0.5f + AiBuffShortfall(8, 0);
    if (score[best] < score[1]) {
        best = 1;
    }
    if (score[best] < score[2]) {
        best = 2;
    }
    if (score[best] < score[3]) {
        best = 3;
    }
    if (score[best] >= 1.0f) {
        found = 0;
        switch (best) {
        case 0:
            if (AiSelectSpell(actor, 0x18) != 0) {
                found = AiPickBuffTarget(1);
            }
            break;
        case 1:
            if (AiSelectSpell(actor, 0x12) != 0) {
                found = AiPickBuffTarget(2);
            }
            break;
        case 2:
            if (AiSelectSpell(actor, 0x1F) != 0) {
                found = AiPickBuffTarget(4);
            }
            break;
        case 3:
            if (AiSelectSpell(actor, 8) != 0) {
                found = AiPickBuffTarget(8);
            }
            break;
        }
        if (found != 0) {
            actor->target = found & 0xF;
            BtlUnitSetState(actor, 0xA0);
            return;
        }
    }
    if (!(actor->stats[0] < 2 && AiBuffShortfall(0xF, 5) > btlPartyLeft * 15)) {
        f32 roll = Random();

        if (roll < 0.6f) {
            if (roll < 0.1f) {
                if (AiTryRandomSkill(actor, 0) != 0) {
                    return;
                }
            }
            actor->target = AiPickTarget(actor, 0, 4);
            BtlUnitSetState(actor, 0x85);
            return;
        }
    } else {
        if ((u32)(*actor->record - 5) < 2 && AiTrySkill(actor, 3, actor->index) != 0) {
            return;
        }
    }
    if (actor->stats[1] == 0) {
        for (i = 0; i < 4; i++) {
            if (btlUnits[i].state == 0xA0 && btlUnits[i].move == 0x12) {
                break;
            }
        }
        if (i >= 4 && AiSelectSpell(actor, 0x12) != 0) {
            actor->target = actor->index;
            BtlUnitSetState(actor, 0xA0);
            return;
        }
    }
    if (AiUseSupportSpell(actor, 0) == 0) {
        actor->target = AiPickTarget(actor, 0, 4);
        BtlUnitSetState(actor, 0x85);
    }
}
