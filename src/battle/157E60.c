#include "common.h"
#include "btl_actor.h"

/* A call through one of the main executable's tables. */
#define SLOT(type, address) ((type)*(s32 *)(address))
/* 0.5 to 1.0 */
#define Random() ((f32)SLOT(s32 (*)(void), 0x101970)() * 0.000030517578125f * 0.5f + 0.5f)

typedef struct {
    s32 unk0;
    u32 frames;
} LocalMotion;
struct ActorData {
    u8 unk0[0xAC];
    s32 experience;
    s32 coins;
    s32 gold;
    s32 bonus;
};
typedef struct {
    s32 experience;
    s32 bonus;
    s32 coins;
    s32 gold;
} Reward;
extern s32 btlActingUnit;
extern s32 btlCameraShot;
extern s32 btlEnemiesLeft;
extern Reward btlReward;
extern void SePlay(s32, f32 *);
extern void BtlSchedActStart(Actor *);
extern void CameraStart(s32, s32, Actor *, s32);
extern void SoundSetVolume(s32, s32, s32);
extern void IpGaugeSetShown(s32);
extern void BtlSchedActFinish(s32);
extern void ShakeOffset(Actor *actor, f32 x, f32 y, f32 z);
extern void BtlUnitMoveDir(Actor *, s32, s32, f32);
extern void BtlUnitSetState(void *object, s32 command);
extern void BtlEnemyDrop(u16, f32 *);
extern s32 BtlMotionEventFind(Actor *, s32, s32 *);

void BtlEnemyStateDie(Actor *actor) {
    struct ActorData *data = ((struct ActorData *)actor->data);

    if (actor->state == 0) {
        switch (actor->step) {
        case 0:
            SePlay(0x15, &actor->position.x);
            BtlSchedActStart(actor);
            if (btlActingUnit == actor->index) {
                if ((btlCameraShot & 0xFFF) == 1) {
                    CameraStart(2, 0x40, actor, 0);
                }
                if (btlEnemiesLeft <= 0) {
                    SoundSetVolume(0x7E, 0x80, 0xF0);
                    IpGaugeSetShown(0);
                }
            }
            actor->time = 0;
            actor->step++;
        case 1:
            if (actor->time >= 0x21) {
                BtlSchedActFinish(actor->index);
                actor->time = 0;
                actor->step++;
            }
            break;
        case 2: {
            f32 x = SLOT(f32 (*)(s32), 0x100A44)(actor->angle) * 5.0f;

            ShakeOffset(actor, x, 0.0f, SLOT(f32 (*)(s32), 0x100598)(actor->angle) * 5.0f);
            if (actor->time >= 8) {
                actor->shake.z = 0.0f;
                actor->shake.y = 0.0f;
                actor->step++;
                actor->shake.x = 0.0f;
                actor->time = -1;
            }
            break;
        }
        case 3:
            if (actor->push > 0.0f) {
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
            actor->angle += 0x1C00;
            actor->scale[0] = Random() * SLOT(f32 (*)(s32), 0x100598)(actor->time << 9);
            actor->scale[1] = Random() * SLOT(f32 (*)(s32), 0x100598)(actor->time << 9);
            actor->scale[2] = Random() * SLOT(f32 (*)(s32), 0x100598)(actor->time << 9);
            if (actor->time >= 0x20) {
                if (btlEnemiesLeft > 0 && btlActingUnit == 0xC) {
                    CameraStart(1, 0x80, 0, 0);
                }
                BtlUnitSetState(actor, 1);
                BtlEnemyDrop(actor->unk250, &actor->position.x);
                {
                    s32 voice = (u16)actor->unk250;

                    if (voice < 3) {
                        btlReward.bonus += data->bonus;
                    }
                }
                actor->unk250 = 3;
                btlReward.experience += data->experience;
                btlReward.coins += data->coins;
                btlReward.gold += data->gold;
            }
            break;
        }
    }
    if (BtlMotionEventFind(actor, 2, 0) != 0) {
        actor->speed = 0.0f;
    }
}
