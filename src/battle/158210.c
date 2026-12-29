#include "common.h"
#include "btl_actor.h"
#include "slots.h"

extern Actor btlUnits[];
extern f32 btlUnitBlend[];
extern s32 gSpecialBattle;
extern void BtlHudLabelMarkShow(Actor *);
extern void FxAfterimageSnapshot(Actor *, s32, f32, f32, f32);
extern s32 SePlay(s32, ActorVec *);
extern void PtclBtlDustSpawn(s32, s32, f32, f32);
extern s32 BtlUnitMoveDir(Actor *, s32, s32, f32);
extern void BtlUnitStateResume(Actor *);
extern void BtlFindOpenSpots(ActorVec *, s32);

#define SIN(a) (((f32 (*)(s32)) * (s32 *)njSinSlot)(a))
#define COS(a) (((f32 (*)(s32)) * (s32 *)njCosSlot)(a))
#define TURN(x, z) ((s32)((double)((f32 (*)(f32, f32)) * (s32 *)atan2fSlot)(x, z) * 65536.0 / 6.283184))
#define FACE(actor, other)                                                                                             \
    TURN(btlUnits[other].position.x - (actor)->position.x, btlUnits[other].position.z - (actor)->position.z)

/* An enemy dodging: a side step, or with option 0x100 a warp away. */
void BtlEnemyStateEvade(Actor *actor) {
    EnemyData *data = actor->data;
    f32 z;
    f32 left;
    f32 right;
    ActorVec point;

    switch (actor->state) {
    case 0:
        switch (actor->step) {
        case 0:
            actor->angle = FACE(actor, actor->attacker);
            left = SIN(actor->angle + 0x4000) * 100.0f + actor->position.x;
            left *= left;
            z = COS(actor->angle + 0x4000) * 100.0f + actor->position.z;
            left += z * z;
            right = SIN(actor->angle - 0x4000) * 100.0f + actor->position.x;
            right *= right;
            z = COS(actor->angle - 0x4000) * 100.0f + actor->position.z;
            right += z * z;
            if (left < right) {
                actor->keep.v.side = 20.0f;
            } else {
                actor->keep.v.side = -20.0f;
            }
            BtlHudLabelMarkShow(actor);
            SET_MOTION_SHAPE(actor, data->motions[0], data->shapes[0], data->events[0], 0.0f);
            actor->keep.origin = actor->position;
            actor->time = 0;
            if (actor->options & 0x100) {
                FxAfterimageSnapshot(actor, 0, 1.0f, 1.0f, 1.0f);
                SePlay(0x1B, &actor->position);
                actor->fade = 0.0f;
                actor->state++;
                actor->step = 0;
                return;
            }
            SePlay(0x1A, &actor->position);
            actor->step++;
        case 1:
            if (actor->time < 6 && !(actor->time & 1)) {
                PtclBtlDustSpawn(2, 0, actor->position.x, actor->position.z);
            }
            actor->angle = FACE(actor, actor->attacker);
            BtlUnitMoveDir(actor, actor->angle + 0x4000, 3, actor->keep.v.side * (1.0f - SIN(actor->time * 0x400)));
            if (actor->time < 4) {
                btlUnitBlend[actor->index] = (4 - actor->time) * 0.25f;
                if (actor->time == 1) {
                    point = actor->position;
                    actor->position = actor->keep.origin;
                    FxAfterimageSnapshot(actor, 0, 0.0f, 0.2f, 0.5f);
                    actor->position = point;
                }
            } else if (actor->time >= 15) {
                actor->time = 0;
                actor->step++;
            }
            break;
        case 2:
            if (actor->time >= 16) {
                BtlUnitStateResume(actor);
            }
            break;
        }
        break;
    case 1:
        switch (actor->step) {
        case 0:
            if (actor->time >= 15) {
                actor->step++;
            }
            break;
        case 1:
            if (gSpecialBattle <= 100) {
                BtlFindOpenSpots(&point, 1);
                actor->goal.x = point.x;
                actor->goal.z = point.y;
            }
            actor->position.x = actor->goal.x;
            actor->position.z = actor->goal.z;
            actor->angle = FACE(actor, actor->attacker);
            actor->time = 0;
            actor->step++;
        case 2:
            if (actor->time >= 2) {
                FxAfterimageSnapshot(actor, 0, 1.0f, 1.0f, 1.0f);
                actor->time = 0;
                actor->step++;
            }
            break;
        case 3:
            BtlUnitMoveDir(actor, 0, 3, 0.0f);
            actor->angle = FACE(actor, actor->attacker);
            actor->fade += 0.0625f;
            if (actor->fade > 1.0f) {
                actor->fade = 1.0f;
                BtlUnitStateResume(actor);
            }
            break;
        }
        break;
    }
}
