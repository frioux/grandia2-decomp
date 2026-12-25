#include "common.h"

extern u8 * D_00236E44;
extern u8 * func_001FCDD8(void);
extern void func_002220B0(void);
extern void func_00222148(s32);
extern void func_002221E0(f32, f32, f32, f32);

void func_00222438(void) {
    void *temp_s0;
    temp_s0 = (*D_00236E44 * 0x74) + (*(s32 *)((u8 *)(func_001FCDD8()) + 0x4C));
    func_00222148((s32) ((*(f32 *)((u8 *)(temp_s0) + 0x60)) * 255.0f) + ((s32) ((*(f32 *)((u8 *)(temp_s0) + 0x5C)) * 255.0f) << 8) + ((s32) ((*(f32 *)((u8 *)(temp_s0) + 0x58)) * 255.0f) << 0x10));
    func_002221E0((*(f32 *)((u8 *)(temp_s0) + 0x64)), (*(f32 *)((u8 *)(temp_s0) + 0x6C)), (*(f32 *)((u8 *)(temp_s0) + 0x68)), (*(f32 *)((u8 *)(temp_s0) + 0x70)));
    func_002220B0();
}
