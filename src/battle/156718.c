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
extern f32 D_00166158[];
extern void func_0011A2C8(void *object, s32 command);
extern void func_00123488(s32 a, s32 b, s32 c, f32 d);
extern void SoundSetVolume(s32 handle, s32 volume, s32 time);
extern void func_0011A400(s32 actor);

void func_00156718(Object *object) {
    func_0011A2C8(object, 0x80);
    object->unkC0 = 1;
    object->unkC8 = gPartyMoves[object->line].distance * 0.0001f - D_00166158[object->actor];
    func_00123488(0, 0x10, 0x20, 0.0f);
    SoundSetVolume(0x7E, 0xFF, 0xF5);
    func_0011A400(object->actor);
}
