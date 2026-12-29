#include "common.h"

extern u8 * D_00236E44;
extern u8 * FldCamConfigGet(void);
extern void FogOn(void);
extern void FogSetColor(s32);
extern void FogSetRange(f32, f32, f32, f32);

void FogApplyPreset(void) {
    void *temp_s0;
    temp_s0 = (*D_00236E44 * 0x74) + (*(s32 *)((u8 *)(FldCamConfigGet()) + 0x4C));
    FogSetColor((s32) ((*(f32 *)((u8 *)(temp_s0) + 0x60)) * 255.0f) + ((s32) ((*(f32 *)((u8 *)(temp_s0) + 0x5C)) * 255.0f) << 8) + ((s32) ((*(f32 *)((u8 *)(temp_s0) + 0x58)) * 255.0f) << 0x10));
    FogSetRange((*(f32 *)((u8 *)(temp_s0) + 0x64)), (*(f32 *)((u8 *)(temp_s0) + 0x6C)), (*(f32 *)((u8 *)(temp_s0) + 0x68)), (*(f32 *)((u8 *)(temp_s0) + 0x70)));
    FogOn();
}
