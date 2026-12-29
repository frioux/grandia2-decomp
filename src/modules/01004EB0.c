#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

void BtlMod100Move62Reaction2(s32 a0) {
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            M(s32, a0, 0x3c) = 0;
            M(s32, a0, 0x10c) = 0;
            M(s32, a0, 0x4c) = 1;
            M(s32, a0, 0x54)++;
        case 1:
            if (M(s32, a0, 0xa4) >= -0x7fff) {
                M(s32, a0, 0xa4) = ((s32)(((f32)(M(s32, a0, 0xa4))) - 2048.0f));
            }
            M(f32, a0, 0x84) = (M(f32, a0, 0x84) + M(f32, a0, 0x10c));
            if (-4e+01f < M(f32, a0, 0x10c)) {
                M(f32, a0, 0x10c) = (M(f32, a0, 0x10c) - 1.0f);
            }
            break;
        }
    }
}
