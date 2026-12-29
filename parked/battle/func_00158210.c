/* Parked: score 1835. Vanishes and reappears beside the target; the target pointer and the motion set-up use other registers. */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct  {
    f32 x;
    f32 z;
} Point;
typedef struct  {
    s32 unk0;
    u32 frames;
} Motion;
typedef struct  {
    u8 unk0[0x28];
    Motion *motion;
    u8 unk2C[0x10];
    s32 sound;
    u8 unk40[0x10];
    s32 motionFlags;
} ActorData;
typedef struct  {
    s32 index;
    u8 unk4[8];
    f32 alpha;
    u8 unk10[0x18];
    Motion *motion;
    s32 sound;
    s32 unk30;
    s32 unk34;
    f32 frame;
    f32 unk3C;
    f32 last;
    f32 end;
    u8 unk48[4];
    s32 unk4C;
    s32 state;
    s32 step;
    u8 unk58[4];
    s32 target;
    u8 unk60[4];
    s32 flags;
    u8 unk68[0x18];
    Vec3 position;
    Vec3 goal;
    u8 unk98[0x10];
    s32 angle;
    u8 unkAC[0x5C];
    Vec3 origin;
    f32 side;
    u8 unk118[8];
    ActorData *data;
    u8 unk124[0x130];
} Actor;
extern Actor btlUnits[];
extern f32 btlUnitBlend[];
extern s32 gSpecialBattle;
extern void BtlHudLabelMarkShow(Actor *actor);
extern void FxAfterimageSnapshot(Actor *actor, s32 kind, f32 r, f32 g, f32 b);
extern s32 SePlay(s32 sound, Vec3 *position);
extern void PtclBtlDustSpawn(s32 a, s32 b, f32 x, f32 z);
extern s32 BtlUnitMoveDir(Actor *actor, s32 angle, s32 flags, f32 distance);
extern void BtlUnitStateResume(Actor *actor);
extern void BtlFindOpenSpots(Point *out, s32 kind);

inline static void SetMotion(Actor *actor, Motion *motion, s32 sound, s32 flags, f32 start) {
    u32 frames = motion->frames;
    if (start < 0.0f) {
        start = 0.0f;
    }
    actor->unk34 = flags;
    actor->unk30 = flags;
    actor->sound = sound;
    actor->last = start;
    actor->frame = start;
    actor->end = ((f32) frames) - 1.0f;
    actor->motion = motion;
}

void BtlEnemyStateEvade(Actor *actor) {
    ActorData *data = actor->data;
    switch (actor->state) {
        case 0:
            switch (actor->step) {
            case 0: {
                f32 x;
                f32 z;
                f32 left;
                f32 right;
                actor->angle = (s32) ((((f32 (*)(f32, f32)) (*((s32 *) 0x10190C)))((&btlUnits[actor->target])->position.x - actor->position.x, (&btlUnits[actor->target])->position.z - actor->position.z) * 65536.0) / 6.283184);
                x = (((f32 (*)(s32)) (*((s32 *) 0x100A44)))(actor->angle + 0x4000) * 100.0f) + actor->position.x;
                z = (((f32 (*)(s32)) (*((s32 *) 0x100598)))(actor->angle + 0x4000) * 100.0f) + actor->position.z;
                left = x * x;
                left += z * z;
                right = x * x;
                x = (((f32 (*)(s32)) (*((s32 *) 0x100A44)))(actor->angle - 0x4000) * 100.0f) + actor->position.x;
                z = (((f32 (*)(s32)) (*((s32 *) 0x100598)))(actor->angle - 0x4000) * 100.0f) + actor->position.z;
                right += z * z;
                if (left < right) {
                    actor->side = 20.0f;
                } else {
                    actor->side = -20.0f;
                }
                BtlHudLabelMarkShow(actor);
                {
                    Motion *motion = data->motion;
                    s32 flags = data->motionFlags;
                    u32 frames;
                    s32 sound;
                    f32 start = 0.0f;

                    frames = motion->frames;
                    actor->motion = motion;
                    sound = data->sound;
                    actor->unk34 = flags;
                    actor->unk30 = flags;
                    actor->sound = sound;
                    actor->last = start;
                    actor->frame = start;
                    actor->end = (f32)frames - 1.0f;
                }
                actor->origin = actor->position;
                actor->unk4C = 0;
                if (actor->flags & 0x100) {
                    FxAfterimageSnapshot(actor, 0, 1.0f, 1.0f, 1.0f);
                    SePlay(0x1B, &actor->position);
                    actor->step = 0;
                    actor->alpha = 0.0f;
                    actor->state++;
                    break;
                }
                SePlay(0x1A, &actor->position);
                actor->step++;
            }
            case 1:
                if ((actor->unk4C < 6) && (!(actor->unk4C & 1))) {
                PtclBtlDustSpawn(2, 0, actor->position.x, actor->position.z);
            }
            {
                s32 angle = (s32) ((((f32 (*)(f32, f32)) (*((s32 *) 0x10190C)))((&btlUnits[actor->target])->position.x - actor->position.x, (&btlUnits[actor->target])->position.z - actor->position.z) * 65536.0) / 6.283184);
                actor->angle = angle;
                BtlUnitMoveDir(actor, angle + 0x4000, 3, (1.0f - ((f32 (*)(s32)) (*((s32 *) 0x100A44)))(actor->unk4C << 10)) * actor->side);
            }
                if (actor->unk4C < 4) {
                btlUnitBlend[actor->index] = (4 - actor->unk4C) * 0.25f;
                if (actor->unk4C == 1) {
                    Vec3 position = actor->position;
                    actor->position = actor->origin;
                    FxAfterimageSnapshot(actor, 0, 0.0f, 0.2f, 0.5f);
                    actor->position = position;
                }
            } else
                if (actor->unk4C >= 15) {
                actor->unk4C = 0;
                actor->step++;
            }
                break;
            case 2:
                if (actor->unk4C >= 16) {
                BtlUnitStateResume(actor);
            }
                break;
        }
            break;
        case 1:
            switch (actor->step) {
            case 0:
                if (actor->unk4C < 15) {
                break;
            }
                actor->step = 1;
            case 1:
                if (gSpecialBattle < 0x65) {
                Point point;
                BtlFindOpenSpots(&point, 1);
                actor->goal.x = point.x;
                actor->goal.z = point.z;
            }
                actor->position.x = actor->goal.x;
                actor->position.z = actor->goal.z;
                actor->angle = (s32) ((((f32 (*)(f32, f32)) (*((s32 *) 0x10190C)))((&btlUnits[actor->target])->position.x - actor->position.x, (&btlUnits[actor->target])->position.z - actor->position.z) * 65536.0) / 6.283184);
                actor->unk4C = 0;
                actor->step++;
            case 2:
                if (actor->unk4C >= 2) {
                FxAfterimageSnapshot(actor, 0, 1.0f, 1.0f, 1.0f);
                actor->unk4C = 0;
                actor->step++;
            }
                break;
            case 3:
                BtlUnitMoveDir(actor, 0, 3, 0.0f);
                actor->angle = (s32) ((((f32 (*)(f32, f32)) (*((s32 *) 0x10190C)))((&btlUnits[actor->target])->position.x - actor->position.x, (&btlUnits[actor->target])->position.z - actor->position.z) * 65536.0) / 6.283184);
                actor->alpha += 0.0625f;
                if (actor->alpha > 1.0f) {
                actor->alpha = 1.0f;
                BtlUnitStateResume(actor);
            }
                break;
        }
            break;
    }
}
