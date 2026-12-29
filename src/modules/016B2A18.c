#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)


void func_016B2A18(s32 a0) {
    f32 v4;
    switch (M(s32, a0, 0x78)) {
    case 0:
        M(s32, a0, 0x74) = 0;
        M(s32, a0, 0x78)++;
    case 1:
        if (M(s32, a0, 0x74) < 31) {
            v4 = njCos((((M(s32, a0, 0x74)) * 0x10000) / 60));
            v4 = ((v4 * -0.5f) + 0.5f);
            M(s32, a0, 0x98) = ((M(s32, a0, 0x98)) + (M(s32, a0, 0x9c)));
            M(f32, a0, 0x90) = (((njSin(M(s32, a0, 0x98)) * 0.0f) * v4) + 1.3e+02f);
            if (M(s32, a0, 0x74) == 30) {
                M(s32, a0, 0x74) = 0;
                M(s32, a0, 0x78)++;
            }
        }
        break;
    case 2:
        if (M(s32, a0, 0x74) < 31) {
            v4 = ((njCos((((M(s32, a0, 0x74)) * 0x10000) / 60)) * -0.5f) + 0.5f);
            M(s32, a0, 0x98) = ((M(s32, a0, 0x98)) + (M(s32, a0, 0x9c)));
            M(f32, a0, 0x90) = ((njSin(M(s32, a0, 0x98)) * 0.0f) + 1.3e+02f);
            M(s32, a0, 0xa0) = ((M(s32, a0, 0xa0)) + ((s32)(((f32)(M(s32, a0, 0xa4))) * v4)));
            if (M(s32, a0, 0x74) == 30) {
                M(s32, a0, 0x78)++;
            }
        }
        break;
    case 3:
        M(s32, a0, 0x98) = ((M(s32, a0, 0x98)) + (M(s32, a0, 0x9c)));
        M(f32, a0, 0x90) = ((njSin(M(s32, a0, 0x98)) * 0.0f) + 1.3e+02f);
        M(s32, a0, 0xa0) = ((M(s32, a0, 0xa0)) + (M(s32, a0, 0xa4)));
        break;
    }
}
