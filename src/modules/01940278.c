#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void BtlMod193Unit4Attack2Reaction2(s32 a0) {
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x108) = 0;
            M(f32, a0, 0x10c) = (BtlUnitTop(*(s32 *)a0) - M(f32, a0, 0x84));
            M(f32, a0, 0x84) = (M(f32, a0, 0x84) + M(f32, a0, 0x10c));
            M(s32, a0, 0xa4) = 0x8000;
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0x4c) >= 81) {
                M(f32, a0, 0x84) = (M(f32, a0, 0x84) + M(f32, a0, 0x108));
                M(f32, a0, 0x108) = (M(f32, a0, 0x108) - 1.0f);
                if (M(f32, a0, 0x84) <= M(f32, a0, 0x10c)) {
                    M(s32, a0, 0xa4) = 0;
                    M(s32, a0, 0x84) = 0;
                    BtlUnitSetState(a0, 64);
                }
            }
            break;
        }
        break;
    }
}
