#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlActingUnitPtr[];

void func_01890228(s32 a0) {
    if ((((M(s32, a0, 0x1c0)) & 6) && (M(s32, a0, 0x50) != 1))) {
        M(s32, a0, 0x108) = 0;
        M(s32, a0, 0x50) = 1;
    }
    if (M(s32, a0, 0x50) == 1) {
        if (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12) {
            if (0.0f <= M(f32, a0, 0x108)) {
                if (68.0f <= M(f32, a0, 0x108)) {
                    BtlHudComboPopupAdd(*(s32 *)a0);
                    M(f32, a0, 0x108) = -1.0f;
                }
                M(f32, a0, 0x108) = (M(f32, a0, 0x108) + 1.0f);
            }
            M(s32, a0, 0x218)--;
            if (M(s32, a0, 0x218) <= 0) {
                M(s32, a0, 0x1c0) = ((M(s32, a0, 0x1c0)) & (-7));
            }
        }
        if (!((M(s32, a0, 0x1c0)) & 6) && (M(s32, a0, 0x4c) >= 68)) {
            BtlUnitStateResume(a0);
        }
    }
}
