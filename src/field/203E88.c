#include "common.h"

extern void ParticleSetCount(s32);
extern void *ParticleGet(s32);

void func_00203E88(void *arg0, s32 arg1) {
    f32 temp_f0;
    s32 var_s1;
    void *temp_v0;
    void *var_s0;
    var_s0 = arg0;
    ParticleSetCount(arg1);
    var_s1 = 0;
    if (arg1 > 0) {
        do {
            temp_v0 = ParticleGet(var_s1);
            var_s1 += 1;
            *((f32 *) (((u8 *) temp_v0) + 0xC)) = (f32) (*((f32 *) (((u8 *) var_s0) + 8)));
            *((u16 *) (((u8 *) temp_v0) + 2)) = (u16) (*((u16 *) (((u8 *) var_s0) + 0)));
            *((f32 *) (((u8 *) temp_v0) + 0x10)) = (f32) (*((f32 *) (((u8 *) var_s0) + 0xC)));
            *((u16 *) (((u8 *) temp_v0) + 4)) = (u16) (*((u16 *) (((u8 *) var_s0) + 2)));
            *((f32 *) (((u8 *) temp_v0) + 0x14)) = (f32) (*((f32 *) (((u8 *) var_s0) + 0x10)));
            *((u16 *) (((u8 *) temp_v0) + 6)) = (u16) (*((u16 *) (((u8 *) var_s0) + 4)));
            *((s32 *) (((u8 *) temp_v0) + 8)) = 0;
            *((f32 *) (((u8 *) temp_v0) + 0x18)) = (f32) (*((f32 *) (((u8 *) var_s0) + 0x14)));
            *((f32 *) (((u8 *) temp_v0) + 0x1C)) = (f32) (*((f32 *) (((u8 *) var_s0) + 0x18)));
            *((f32 *) (((u8 *) temp_v0) + 0x20)) = (f32) (*((f32 *) (((u8 *) var_s0) + 0x1C)));
            *((f32 *) (((u8 *) temp_v0) + 0x24)) = (f32) (*((f32 *) (((u8 *) var_s0) + 0x20)));
            *((f32 *) (((u8 *) temp_v0) + 0x28)) = (f32) (*((f32 *) (((u8 *) var_s0) + 0x24)));
            temp_f0 = *((f32 *) (((u8 *) var_s0) + 0x28));
            var_s0 += 0x2C;
            *((f32 *) (((u8 *) temp_v0) + 0x2C)) = temp_f0;
        }
        while (var_s1 < arg1);
    }
}
