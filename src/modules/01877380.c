#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;


void BtlMod187Unit4Attack2Reaction(s32 a0) {
    s32 v4;
    s32 pad8;
    s32 padC;
    f32 v10[4];
    f32 v20[4];
    switch (M(s32, a0, 0x50)) {
    case 0:
        switch (M(s32, a0, 0x54)) {
        case 0:
            v4 = M(s32, a0, 0x120);
            M(s32, a0, 0x28) = M(s32, v4, 0x5c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x94);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            M(f32, a0, 0x40) = M(f32, a0, 0x44);
            M(s32, a0, 0x34) = 0;
            *(Block12 *)((u8 *)v10) = *(Block12 *)(UnitPartPosition(4, 57));
            v10[0] = (v10[0] - M(f32, a0, 0x80));
            *(s32 *)&v10[1] = 0;
            v10[2] = (v10[2] - M(f32, a0, 0x88));
            njUnitVector(((u8 *)v10));
            M(f32, a0, 0x108) = v10[0];
            M(f32, a0, 0x10c) = v10[2];
            M(s32, a0, 0x4c) = 0;
            M(s32, a0, 0x54)++;
        case 1:
            ShakeOffset(a0, ((-(M(f32, a0, 0x10c))) * 5.0f), 0.0f, (M(f32, a0, 0x108) * 5.0f));
            M(f32, a0, 0x80) = (M(f32, a0, 0x80) + (M(f32, a0, 0x108) + M(f32, a0, 0x108)));
            M(f32, a0, 0x88) = (M(f32, a0, 0x88) + (M(f32, a0, 0x10c) + M(f32, a0, 0x10c)));
            if (M(s32, a0, 0x4c) >= 32) {
                M(s32, a0, 0x54)++;
                M(f32, a0, 0x98) = M(f32, a0, 0x9c) = M(f32, a0, 0xa0) = 0.0f;
            }
            break;
        case 2:
            *(Block12 *)((u8 *)v20) = *(Block12 *)(UnitPartPosition(4, 57));
            v20[0] = (v20[0] - M(f32, a0, 0x80));
            v20[1] = (v20[1] - M(f32, a0, 0x84));
            v20[2] = (v20[2] - M(f32, a0, 0x88));
            njUnitVector(((u8 *)v20));
            M(f32, a0, 0x108) = v20[0];
            M(f32, a0, 0x10c) = v20[1];
            M(f32, a0, 0x110) = v20[2];
            M(f32, a0, 0x114) = 1e+01f;
            M(s32, a0, 0x54)++;
        case 3:
            M(f32, a0, 0x80) = (M(f32, a0, 0x80) + (M(f32, a0, 0x108) * M(f32, a0, 0x114)));
            M(f32, a0, 0x84) = (M(f32, a0, 0x84) + (M(f32, a0, 0x10c) * M(f32, a0, 0x114)));
            M(f32, a0, 0x88) = (M(f32, a0, 0x88) + (M(f32, a0, 0x110) * M(f32, a0, 0x114)));
            M(f32, a0, 0x114) = (M(f32, a0, 0x114) + 1.0f);
            break;
        }
        break;
    }
    v4 = UnitPartPosition(4, 57);
    if ((njSqrt((((*(f32 *)v4 - M(f32, a0, 0x80)) * (*(f32 *)v4 - M(f32, a0, 0x80))) + ((M(f32, v4, 0x8) - M(f32, a0, 0x88)) * (M(f32, v4, 0x8) - M(f32, a0, 0x88))))) < M(f32, a0, 0x114))) {
        M(f32, a0, 0x98) = M(f32, a0, 0x9c) = M(f32, a0, 0xa0) = 0.0f;
        M(s32, a0, 0xc) = 0;
        M(s32, a0, 0x50) = 1;
    }
    if (BtlMotionEventFind(a0, 2, 0)) {
        M(s32, a0, 0x3c) = 0;
    }
}
