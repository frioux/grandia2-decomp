#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))
#define Random() (SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f)

typedef struct {
    u8 unk0[0x17];
    s8 kind;
    u8 unk18[0x54];
} Move;

typedef struct {
    s32 choice[6];
} Plan;

typedef struct {
    u8 unk0[0x58];
    s32 target;
    u8 unk5C[0x1C];
    s32 move;
    u8 unk7C[0xA4];
    s32 *kind;
} Actor;

extern Plan aiSkillUse[];
extern Move *gPartyMoves;
extern s32 AiTrySkill(Actor *, s32, s32);
extern s32 AiTryOffenseSpell(Actor *, s32);
extern void AiCriticalNearestToAct(Actor *);
extern s32 AiPickTarget(Actor *, s32, s32);
extern void BtlUnitSetState(Actor *, s32);

void AiTacticAllOut(Actor *actor) {
    s32 i;
    s32 rank;

    if (Random() < 0.6f) {
        s32 *choice = aiSkillUse[*actor->kind].choice;

        for (rank = 6; rank > 0; rank--) {
            for (i = 0; i < 6; i++, choice++) {
                if ((*choice & 0xF) == rank && AiTrySkill(actor, i, 0) != 0) {
                    if (gPartyMoves[actor->move].kind == 5) {
                        actor->target = AiPickTarget(actor, 0, 7);
                    } else {
                        actor->target = AiPickTarget(actor, 0, 4);
                    }
                    return;
                }
            }
            choice -= 6;
        }
    }
    if ((Random() < 0.6f && AiTryOffenseSpell(actor, 1) != 0) || (Random() < 0.6f && AiTryOffenseSpell(actor, 2) != 0) || AiTryOffenseSpell(actor, 3) != 0 || AiTryOffenseSpell(actor, 4) != 0) {
        return;
    }
    if (Random() < 0.7f) {
        AiCriticalNearestToAct(actor);
        return;
    }
    actor->target = AiPickTarget(actor, 0, 4);
    BtlUnitSetState(actor, 0x85);
}
