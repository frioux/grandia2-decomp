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

extern void func_0011A2C8(void *object, s32 command);
extern void func_00123488(s32 a, s32 b, s32 c, f32 d);
extern void SoundSetVolume(s32 handle, s32 volume, s32 time);
extern void func_0011A400(s32 actor);

void func_00158C98(Object *object) {
    u8 *record = object->record;

    func_0011A2C8(object, 0x80);
    record += object->line * 0x3C;
    object->unkC0 = 1;
    object->unkC8 = *(s16 *)(record + 0x104) * 0.0001f;
    func_00123488(0, 0x10, 0x20, 0.0f);
    SoundSetVolume(0x7E, 0xFF, 0xF5);
    func_0011A400(object->actor);
}
