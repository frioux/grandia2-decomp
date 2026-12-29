#include "common.h"

extern u8 * gSaveTimeOfDayPtr;
extern u8 * FldCamConfigGet(void);
extern void FogOn(void);
extern void FogSetColor(s32);
extern void FogSetRange(f32, f32, f32, f32);

typedef struct {
    u8 pad0[0x58];
    f32 unk58;
    f32 unk5C;
    f32 unk60;
    f32 unk64;
    f32 unk68;
    f32 unk6C;
    f32 unk70;
} S222438_temp_s0;

void FogApplyPreset(void) {
    S222438_temp_s0 *temp_s0;
    temp_s0 = (*gSaveTimeOfDayPtr * 0x74) + (*(s32 *)((u8 *)(FldCamConfigGet()) + 0x4C));
    FogSetColor((s32) ((temp_s0->unk60) * 255.0f) + ((s32) ((temp_s0->unk5C) * 255.0f) << 8) + ((s32) ((temp_s0->unk58) * 255.0f) << 0x10));
    FogSetRange((temp_s0->unk64), (temp_s0->unk6C), (temp_s0->unk68), (temp_s0->unk70));
    FogOn();
}
