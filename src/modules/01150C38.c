#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[3]; } Block12;

extern u8 btlUnitsPtr[];

void func_01150C38(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    f32 v10[4];
    v4 = ((M(s32, a0, 0x118)) + 24);
    switch (*(s32 *)v4) {
    case 1:
    case 2:
        M(f32, v4, 0x20) = (M(f32, v4, 0x20) + -1.0f);
        M(f32, v4, 0x10) = (M(f32, v4, 0x10) + M(f32, v4, 0x1c));
        M(f32, v4, 0x14) = (M(f32, v4, 0x14) + M(f32, v4, 0x20));
        M(f32, v4, 0x18) = (M(f32, v4, 0x18) + M(f32, v4, 0x24));
        if (*(s32 *)v4 == 1) {
            v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
            if (njSqrt((((M(f32, v4, 0x10) - M(f32, v8, 0x80)) * (M(f32, v4, 0x10) - M(f32, v8, 0x80))) + ((M(f32, v4, 0x18) - M(f32, v8, 0x88)) * (M(f32, v4, 0x18) - M(f32, v8, 0x88))))) < M(f32, v8, 0x70)) {
                BtlHitResolve(a0, v8, ((M(s32, a0, 0xa8)) + 0x8000));
                M(f32, v4, 0x1c) = (M(f32, v4, 0x1c) * -0.25f);
                M(f32, v4, 0x20) = 4.0f;
                M(f32, v4, 0x24) = (M(f32, v4, 0x24) * -0.25f);
                M(s32, v4, 0xc) = (((M(s32, v4, 0xc)) + 0x8000) & 0xffff);
                (*(s32 *)v4)++;
            }
        } else if (M(f32, v4, 0x14) <= 2e+01f) {
            M(f32, v4, 0x14) = 2e+01f;
            vC = (njSqrt((((M(f32, a0, 0x80) - M(f32, v4, 0x10)) * (M(f32, a0, 0x80) - M(f32, v4, 0x10))) + ((M(f32, a0, 0x88) - M(f32, v4, 0x18)) * (M(f32, a0, 0x88) - M(f32, v4, 0x18))))) / 5.0f);
            M(f32, v4, 0x1c) = ((M(f32, a0, 0x80) - M(f32, v4, 0x10)) / vC);
            M(s32, v4, 0x20) = 0;
            M(f32, v4, 0x24) = ((M(f32, a0, 0x88) - M(f32, v4, 0x18)) / vC);
            PtclBtlDustSpawn(128, M(f32, v4, 0x10), M(f32, v4, 0x18), 0);
            M(s32, v4, 0x4) = 0;
            (*(s32 *)v4)++;
        }
        M(s32, v4, 0x8) = (((M(s32, v4, 0x8)) + 0x1000) & 0xffff);
        break;
    case 3:
        if (M(s32, v4, 0x4) < 16) {
            M(s32, v4, 0x4)++;
            if (M(s32, v4, 0x4) == 16) {
                v8 = M(s32, a0, 0x118);
                PointTrailFree(M(s32, v8, 0x14));
            }
        } else {
            M(f32, v4, 0x10) = (M(f32, v4, 0x10) + (M(f32, v4, 0x1c) * 2.0f));
            M(f32, v4, 0x18) = (M(f32, v4, 0x18) + (M(f32, v4, 0x24) * 2.0f));
            if (njSqrt((((M(f32, a0, 0x80) - M(f32, v4, 0x10)) * (M(f32, a0, 0x80) - M(f32, v4, 0x10))) + ((M(f32, a0, 0x88) - M(f32, v4, 0x18)) * (M(f32, a0, 0x88) - M(f32, v4, 0x18))))) < 2e+02f) {
                PtclBtlDustSpawn(128, M(f32, v4, 0x10), M(f32, v4, 0x18), 0);
                M(Block12, v4, 28) = M(Block12, v4, 16);
                M(s32, v4, 0x4) = 0;
                (*(s32 *)v4)++;
            }
        }
        break;
    case 4:
        M(s32, v4, 0x4)++;
        v10[0] = v10[1] = v10[2] = 0.0f;
        *(s32 *)&v10[3] = 17;
        BtlUnitCalcModelPoints(a0, ((u8 *)v10), 1);
        M(f32, v4, 0x10) = (((v10[0] - M(f32, v4, 0x1c)) * (((f32)(M(s32, v4, 0x4))) * 0.03125f)) + M(f32, v4, 0x1c));
        M(f32, v4, 0x14) = (((v10[1] - M(f32, v4, 0x20)) * (((f32)(M(s32, v4, 0x4))) * 0.03125f)) + M(f32, v4, 0x20));
        M(f32, v4, 0x14) = (M(f32, v4, 0x14) + (njSin(((M(s32, v4, 0x4)) * 0x400)) * 6e+01f));
        M(f32, v4, 0x18) = (((v10[2] - M(f32, v4, 0x24)) * (((f32)(M(s32, v4, 0x4))) * 0.03125f)) + M(f32, v4, 0x24));
        if (M(s32, v4, 0x4) >= 32) {
            *(s32 *)v4 = 0;
        }
        break;
    }
}
