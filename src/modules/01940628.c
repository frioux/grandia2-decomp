#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod193CameraShot12(s32 a0, s32 a1) {
    s32 v8;
    if (!M(s32, a1, 0x8)) {
        v8 = ((((M(s32, M(s32, a1, 0xc), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)) + 128);
        M(s32, a0, 0x50) = ((((s32)((((double)(atan2f(*(f32 *)v8, M(f32, v8, 0x8)))) * 65536.0) / 6.283184)) + 0x1080) & 0xffff);
    }
}
