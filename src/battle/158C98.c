#include "common.h"
#include "btl_actor.h"

typedef struct {
    u8 unk0[0x3C];
} Unk120;

extern void BtlUnitSetState(void *object, s32 command);
extern void BtlLightFadeStart(s32 a, s32 b, s32 c, f32 d);
extern void SoundSetVolume(s32 handle, s32 volume, s32 time);
extern void BtlSchedActFinish(s32 actor);

void BtlEnemyStartRecovery(Actor *object) {
    u8 *record = ((u8 *)object->data);

    BtlUnitSetState(object, 0x80);
    record += object->skill * 0x3C;
    object->unkC0 = 1;
    object->charge = *(s16 *)(record + 0x104) * 0.0001f;
    BtlLightFadeStart(0, 0x10, 0x20, 0.0f);
    SoundSetVolume(0x7E, 0xFF, 0xF5);
    BtlSchedActFinish(object->index);
}
