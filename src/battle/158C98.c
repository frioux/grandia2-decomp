#include "common.h"

typedef struct {
    u8 unk0[0x3C];
} Unk120;

typedef struct {
    s32 actor;
    u8 unk4[0x70];
    s32 line;
    u8 unk78[0x48];
    s32 unkC0;
    s32 unkC4;
    f32 unkC8;
    u8 unkCC[0x54];
    u8 *record;
} Object;

extern void BtlUnitSetState(void *object, s32 command);
extern void BtlLightFadeStart(s32 a, s32 b, s32 c, f32 d);
extern void SoundSetVolume(s32 handle, s32 volume, s32 time);
extern void BtlSchedActFinish(s32 actor);

void BtlEnemyStartRecovery(Object *object) {
    u8 *record = object->record;

    BtlUnitSetState(object, 0x80);
    record += object->line * 0x3C;
    object->unkC0 = 1;
    object->unkC8 = *(s16 *)(record + 0x104) * 0.0001f;
    BtlLightFadeStart(0, 0x10, 0x20, 0.0f);
    SoundSetVolume(0x7E, 0xFF, 0xF5);
    BtlSchedActFinish(object->actor);
}
