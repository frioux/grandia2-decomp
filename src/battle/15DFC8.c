#include "common.h"

/* The effect being loaded or run. */
typedef struct {
    s32 active;
    s32 number;
    s32 unk8;
    s32 unkC;
    f32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} Effect;

extern Effect btlEffects;
extern s32 ArchiveReadAsync(s32 archive, s32 entry, void *buffer);

void EffectLoad(s32 effect, s32 arg, f32 value) {
    if (btlEffects.active != 0) {
        return;
    }
    if (effect == 0) {
        effect = 1;
    }
    if ((u32)effect < 0x81) {
        btlEffects.active = 1;
        btlEffects.unk10 = value;
        btlEffects.unk18 = arg;
        btlEffects.number = effect;
        btlEffects.unk8 = 0;
        btlEffects.unk24 = 0;
        btlEffects.unk20 = 0;
        if (effect < 0x3D) {
            ArchiveReadAsync(1, effect + 0x42, 0);
        } else {
            ArchiveReadAsync(1, effect + 6, 0);
        }
    }
}
