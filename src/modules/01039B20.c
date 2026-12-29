#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;


void BtlMod103CameraShot4(s32 a0, s32 a1) {
    f32 v8;
    f32 vC;
    switch (M(s32, a1, 0x8)) {
    case 0:
        M(s32, a1, 0x4) = 0x140;
        M(s32, a1, 0x8)++;
    case 1:
        v8 = (1.0f - njSin(((s32)((((f32)(M(s32, a1, 0x4))) / 3.2e+02f) * 16384.0f))));
        vC = njSin(((s32)((((f32)(M(s32, a1, 0x4))) / 3.2e+02f) * 32768.0f)));
        M(f32, a0, 0x58) = (3.5e+02f - (vC * 1.4e+02f));
        M(s32, a0, 0x4c) = ((s32)(((((f32)(0x2e00 - (M(s32, a0, 0x24)))) * v8) + ((f32)(M(s32, a0, 0x24)))) + (vC * 4096.0f)));
        M(s32, a0, 0x50) = ((s32)(((f32)(M(s32, a0, 0x28))) - (v8 * 56832.0f)));
        M(s32, a0, 0x54) = ((s32)((((f32)(0x100 - (M(s32, a0, 0x2c)))) * v8) + ((f32)(M(s32, a0, 0x2c)))));
        M(Block12, a0, 52) = *(Block12 *)(UnitPartPosition(*(s32 *)(M(s32, a1, 0xc)), 1));
        if (!((M(s32, M(s32, a1, 0xc), 0x58) != 4) || !(M(s32, a1, 0x4) < 160))) {
            M(f32, a0, 0x38) = (M(f32, a0, 0x38) + (((f32)(160 - (M(s32, a1, 0x4)))) * 0.9375f));
        }
        if (M(s32, a1, 0x4) <= 0) {
            M(f32, a0, 0x10) = M(f32, a0, 0x38);
            M(s32, a1, 0x4) = 0;
            M(s32, a1, 0x8)++;
        }
        break;
    case 2:
        if (0.0f < M(f32, M(s32, a1, 0xc), 0x108)) {
            M(f32, M(s32, a1, 0xc), 0x108) = (M(f32, M(s32, a1, 0xc), 0x108) * -1.0f);
            M(s32, a1, 0x4) = 32;
        }
        if (M(s32, a1, 0x4) > 0) {
            if (((M(s32, a1, 0x4)) & 2)) {
                M(f32, a0, 0x38) = (M(f32, a0, 0x10) + ((((f32)(M(s32, a1, 0x4))) * M(f32, M(s32, a1, 0xc), 0x108)) / 32.0f));
            } else {
                M(f32, a0, 0x38) = (M(f32, a0, 0x10) - ((((f32)(M(s32, a1, 0x4))) * M(f32, M(s32, a1, 0xc), 0x108)) / 32.0f));
            }
        }
        break;
    }
    M(s32, a1, 0x4)--;
}
