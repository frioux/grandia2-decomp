#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod19FCameraShot(s32 a0, s32 a1) {
    if (!M(s32, a1, 0x8)) {
        M(f32, a0, 0x58) = 512.0f;
        M(s32, a0, 0x4c) = 0x3800;
        M(s32, a0, 0x54) = 0;
        switch (*(s32 *)(M(s32, M(s32, a1, 0xc), 0x11c))) {
        case 5:
            M(s32, a0, 0x50) = ((s32)((((double)(atan2f((M(f32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x80) - M(f32, (((M(s32, ((*(s32 *)btlUnitsPtr) + 0xba4), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x80)), (M(f32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x88) - M(f32, (((M(s32, ((*(s32 *)btlUnitsPtr) + 0xba4), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x88))))) * 65536.0) / 6.283184));
            break;
        case 6:
            M(s32, a0, 0x50) = (((s32)((((double)(atan2f((M(f32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x80) - M(f32, (((M(s32, ((*(s32 *)btlUnitsPtr) + 0xdf8), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x80)), (M(f32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x88) - M(f32, (((M(s32, ((*(s32 *)btlUnitsPtr) + 0xdf8), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x88))))) * 65536.0) / 6.283184)) - 0x1c00);
            break;
        case 7:
            M(s32, a0, 0x50) = (((s32)((((double)(atan2f((M(f32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x80) - M(f32, (((M(s32, ((*(s32 *)btlUnitsPtr) + 0x104c), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x80)), (M(f32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x88) - M(f32, (((M(s32, ((*(s32 *)btlUnitsPtr) + 0x104c), 0x58)) * 0x254) + (*(s32 *)btlUnitsPtr)), 0x88))))) * 65536.0) / 6.283184)) + 0x1c00);
            break;
        }
        M(s32, a0, 0x50) = ((M(s32, a0, 0x50)) & 0xffff);
        M(f32, a0, 0x34) = M(f32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x80);
        M(f32, a0, 0x38) = (M(f32, ((*(s32 *)btlUnitsPtr) + 0xba4), 0x84) - 3e+01f);
        M(f32, a0, 0x3c) = M(f32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x88);
        M(s32, a1, 0x8)++;
    }
}
