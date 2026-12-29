#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_011C2C18(s32 a0, s32 a1) {
    switch (M(s32, a1, 0x160)) {
    case 0:
        break;
    case 1:
        if (((M(f32, a1, 0x190) + 15.0f) >= M(f32, a1, 0x180))) {
            M(s32, a1, 0x164) = 0;
            M(s32, a1, 0x160)++;
        }
    case 2:
        if (M(s32, a1, 0x160) == 2) {
            if (M(s32, a1, 0x164) == 20) {
                M(s32, a1, 0x15c) = SePlayHeld(0x7cc, 0);
            } else if (M(s32, a1, 0x164) == 40) {
                M(s32, a1, 0x1a8) = 0;
                M(s32, a1, 0x1a4)++;
            } else if (M(s32, a1, 0x164) == 160) {
                BtlMotionSetTime(a0, (M(f32, a0, 0x44) + 0.5f));
                M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
                M(f32, a0, 0x40) = M(f32, a0, 0x44);
                M(s32, a0, 0x34) = 0;
            }
        }
    case 3:
        M(f32, a1, 0x190) = (M(f32, a1, 0x190) + 15.0f);
        if (M(f32, a1, 0x190) >= M(f32, a1, 0x180)) {
            M(f32, a1, 0x190) = (M(f32, a1, 0x190) - 2e+02f);
        }
        M(s32, a1, 0x164)++;
        if (M(s32, a1, 0x160) == 3) {
            M(f32, a1, 0x198) = (M(f32, a1, 0x198) + 15.0f);
            if (M(f32, a1, 0x198) >= M(f32, a1, 0x180)) {
                M(s32, a1, 0x1a4)++;
                M(s32, a1, 0x160) = 0;
                if (M(s32, a1, 0x15c) != -1) {
                    sdStop(M(s32, a1, 0x15c));
                }
            }
        }
        break;
    }
}
