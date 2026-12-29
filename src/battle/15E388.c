#include "common.h"
#include "battle.h"
#include "btl_actor.h"

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    s32 state;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 handle;
    Vec points[32];
    s32 unk19C;
    s32 unk1A0;
    void *model;
    void *texture;
    s32 unk1AC;
    u8 unk1B0[0x14];
} Trail;

extern Trail *unitEffects[12];
extern void *BattleAlloc(s32 size);
extern void BattleFree(void *block);
extern void EnvLightFree(s32 handle);
extern s32 EnvLightAlloc(s32 mask);
extern void EnvLightSetColor(s32 handle, f32 a, f32 b, f32 c, f32 d);
extern void EnvLightSetRange(s32 handle, f32 a, f32 b);

void UnitEffectSetState(s32 slot, s32 command) {
    Trail *trail;
    Vec *point;
    s32 i;

    if (unitEffects[slot] != 0) {
        trail = unitEffects[slot];
        if (command == 1) {
            if (trail->state == command) {
                return;
            }
            EnvLightFree(trail->handle);
            if (trail->model != 0) {
                mReleaseTexture(trail->texture);
                BattleFree(trail->model);
                BattleFree(trail->texture);
                trail->model = 0;
            }
        }
    } else {
        if (command != 1) {
            return;
        }
        trail = unitEffects[slot] = BattleAlloc(sizeof(Trail));
    }
    trail->state = command;
    trail->unk8 = 0;
    trail->unk4 = 0;
    if (command == 1) {
        trail->unkC = 0;
        trail->unk14 = 0;
        trail->unk1A0 = 0;
        trail->unk19C = 0;
        trail->handle = EnvLightAlloc((0xFFFF - (command << slot)) | 0x10000);
        EnvLightSetColor(trail->handle, 1.0f, 2.0f, 2.0f, 1.5f);
        EnvLightSetRange(trail->handle, 128.0f, 512.0f);
        point = trail->points;
        for (i = 0; i < 32; i++, point++) {
            point->y = 320.0f;
        }
        trail->model = 0;
        trail->unk1AC = 0;
    }
}
