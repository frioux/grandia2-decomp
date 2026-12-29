#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];

void BtlMod187MotionPre(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    v4 = M(s32, a0, 0x11c);
    vC = *(s32 *)v4;
    if (!vC) {
        v8 = ((*(s32 *)btlUnitsPtr) + 0x950);
        vC = 4;
        while (vC < 8) {
            if (((M(s32, v8, 0x48) >= 64) && (M(s32, v8, 0xc0) == 2) && (M(f32, v8, 0xc8) <= 0.0f))) {
                break;
            }
            vC = (vC + 1);
            v8 = (v8 + 0x254);
        }
    } else {
        v8 = ((*(s32 *)btlUnitsPtr) + (vC * 0x254));
    }
    if (vC < 8) {
        if (((M(s32, a0, 0x48) != 128) && (M(s32, a0, 0x48) != 164))) {
        } else {
            M(s32, v4, 0x4) = M(s32, a0, 0x48);
            M(s32, v4, 0x8) = M(s32, a0, 0x50);
            *(s32 *)v4 = vC;
            BtlUnitSetState(a0, 165);
        }
        M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0xd8) = 1;
        M(s32, ((*(s32 *)btlUnitsPtr) + 0xba4), 0xd8) = 1;
        M(s32, ((*(s32 *)btlUnitsPtr) + 0xdf8), 0xd8) = 1;
        M(s32, ((*(s32 *)btlUnitsPtr) + 0x104c), 0xd8) = 1;
    }
}
