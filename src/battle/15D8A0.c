#include "common.h"
#include "btl_actor.h"
#include "battle.h"
#include "slots.h"

typedef struct {
    u8 pad0[0x22];
    s16 time;
    u8 pad24[0x2C];
} Record15D8A0;

extern Record15D8A0 *btlChrParams;
extern s32 gSpecialBattle;
extern s32 AiTryRevive(Actor *);
extern s32 AiPickTarget(Actor *, s32, s32);
extern void BtlUnitSetState(Actor *, s32);
extern void BtlFindOpenSpots(f32 *, s32);

/* A creature's choice when its turn comes: guard at random, or start a move. */
void AiTacticSaving(Actor *actor) {
    f32 spot[4];

    if (AiTryRevive(actor) != 0) {
        return;
    }
    if ((f32)syRand() * 3.0517578125e-05f < 0.7f) {
        actor->target = AiPickTarget(actor, 0, 4);
        BtlUnitSetState(actor, 0x84);
        return;
    }
    if (gSpecialBattle < 101) {
        BtlFindOpenSpots(spot, 1);
        actor->goal.x = spot[0];
        actor->goal.z = spot[1];
    }
    actor->unkC0 = 1;
    actor->charge = btlChrParams[*((s32 *)actor->data) - 1].time * 0.0001f;
    actor->flags |= 0x10;
    BtlUnitSetState(actor, 0x80);
}
