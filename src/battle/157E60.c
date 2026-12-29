#include "common.h"

/* A call through one of the main executable's tables. */
#define SLOT(type, address) ((type)*(s32 *)(address))
/* 0.5 to 1.0 */
#define Random() ((f32)SLOT(s32 (*)(void), 0x101970)() * 0.000030517578125f * 0.5f + 0.5f)

typedef struct {
    s32 unk0;
    u32 frames;
} Motion;
typedef struct {
    s32 index;
    u8 unk4[0x24];
    Motion *motion;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    f32 frame;
    f32 speed;
    f32 last;
    f32 end;
    u8 unk48[4];
    s32 timer;
    s32 delay;
    s32 step;
    u8 unk58[0x10];
    f32 push;
    u8 unk6C[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 unk8C[0xC];
    f32 shakeX;
    f32 shakeY;
    f32 shakeZ;
    u8 unkA4[4];
    s32 angle;
    u8 unkAC[8];
    f32 spin[3];
    u8 unkC0[0x60];
    struct ActorData *data;
    u8 unk124[0x12C];
    s32 voice;
} Actor;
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
    struct ActorData *data = actor->data;

    if (actor->delay == 0) {
        switch (actor->step) {
        case 0:
            SePlay(0x15, &actor->x);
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
            actor->timer = 0;
            actor->step++;
        case 1:
            if (actor->timer >= 0x21) {
                BtlSchedActFinish(actor->index);
                actor->timer = 0;
                actor->step++;
            }
            break;
        case 2: {
            f32 x = SLOT(f32 (*)(s32), 0x100A44)(actor->angle) * 5.0f;

            ShakeOffset(actor, x, 0.0f, SLOT(f32 (*)(s32), 0x100598)(actor->angle) * 5.0f);
            if (actor->timer >= 8) {
                actor->shakeZ = 0.0f;
                actor->shakeY = 0.0f;
                actor->step++;
                actor->shakeX = 0.0f;
                actor->timer = -1;
            }
            break;
        }
        case 3:
            if (actor->push > 0.0f) {
                BtlUnitMoveDir(actor, actor->angle + 0x8000, 3, actor->push);
                actor->push -= 1.0f;
            }
            actor->angle += 0x1C00;
            actor->spin[0] = Random() * SLOT(f32 (*)(s32), 0x100598)(actor->timer << 9);
            actor->spin[1] = Random() * SLOT(f32 (*)(s32), 0x100598)(actor->timer << 9);
            actor->spin[2] = Random() * SLOT(f32 (*)(s32), 0x100598)(actor->timer << 9);
            if (actor->timer >= 0x20) {
                if (btlEnemiesLeft > 0 && btlActingUnit == 0xC) {
                    CameraStart(1, 0x80, 0, 0);
                }
                BtlUnitSetState(actor, 1);
                BtlEnemyDrop(actor->voice, &actor->x);
                {
                    s32 voice = (u16)actor->voice;

                    if (voice < 3) {
                        btlReward.bonus += data->bonus;
                    }
                }
                actor->voice = 3;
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
