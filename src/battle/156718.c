#include "common.h"

typedef struct {
    s32 actor;
    u8 unk4[0x74];
    s32 line;
    u8 unk7C[0x44];
    s32 unkC0;
    s32 unkC4;
    f32 unkC8;
} Object;

typedef struct {
    u8 unk0[0x22];
    s16 distance;
    u8 unk24[0x48];
} Unk161AF0;

extern Unk161AF0 *gPartyMoves;
extern f32 btlUnitRecoveryBonus[];
extern void BtlUnitSetState(void *object, s32 command);
extern void BtlLightFadeStart(s32 a, s32 b, s32 c, f32 d);
extern void SoundSetVolume(s32 handle, s32 volume, s32 time);
extern void BtlSchedActFinish(s32 actor);

void BtlChrStartRecovery(Object *object) {
    BtlUnitSetState(object, 0x80);
    object->unkC0 = 1;
    object->unkC8 = gPartyMoves[object->line].distance * 0.0001f - btlUnitRecoveryBonus[object->actor];
    BtlLightFadeStart(0, 0x10, 0x20, 0.0f);
    SoundSetVolume(0x7E, 0xFF, 0xF5);
    BtlSchedActFinish(object->actor);
}

typedef struct {
    u8 pad0[0x74];
    s32 variant;
    u8 pad78[0x70];
    void (*handler)(void);
    void (*previous)(void);
} Actor1567C8;

extern void BtlEnemyStateNone(void);
extern void BtlEnemyStateWait(void);
extern void BtlEnemyStateHitRecover(void);
extern void BtlEnemyStateHitBlocked(void);
extern void BtlEnemyStateHit(void);
extern void BtlEnemyStateDie(void);
extern void BtlEnemyStateEvade(void);
extern void ActionEnemyChargeMove(void);
extern void ActionEnemyMeleeMove(void);
extern void ActionEnemyCastMove(void);

/* Picks the per-frame handler for an action number. */
void ActionSetHandler(Actor1567C8 *actor, s32 action) {
    switch (action) {
    case 2:
        actor->handler = BtlEnemyStateDie;
        break;
    case 0x40:
        actor->handler = BtlEnemyStateHitRecover;
        break;
    case 0x45:
        actor->handler = BtlEnemyStateHitBlocked;
        break;
    case 0x41:
        actor->handler = BtlEnemyStateHit;
        break;
    case 0x42:
        actor->handler = BtlEnemyStateHit;
        break;
    case 0x44:
        actor->handler = BtlEnemyStateEvade;
        break;
    case 0x7F:
        actor->handler = actor->previous;
        break;
    case 0x80:
        actor->handler = BtlEnemyStateWait;
        break;
    case 0xA4:
        actor->handler = ActionEnemyChargeMove;
        break;
    case 0xA5:
        if (actor->variant == 0) {
            actor->handler = ActionEnemyMeleeMove;
        } else {
            actor->handler = ActionEnemyCastMove;
        }
        break;
    default:
        actor->handler = BtlEnemyStateNone;
        break;
    }
}
