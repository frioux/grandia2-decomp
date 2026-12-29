#include "common.h"

extern u8 * D_00236E44;
extern u8 * func_001FCDD8(void);
extern void func_002220B0(void);
extern void func_00222148(s32);
extern void func_002221E0(f32, f32, f32, f32);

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

void func_00222438(void) {
    S222438_temp_s0 *temp_s0;
    temp_s0 = (*D_00236E44 * 0x74) + (*(s32 *)((u8 *)(func_001FCDD8()) + 0x4C));
    func_00222148((s32) ((temp_s0->unk60) * 255.0f) + ((s32) ((temp_s0->unk5C) * 255.0f) << 8) + ((s32) ((temp_s0->unk58) * 255.0f) << 0x10));
    func_002221E0((temp_s0->unk64), (temp_s0->unk6C), (temp_s0->unk68), (temp_s0->unk70));
    func_002220B0();
}
