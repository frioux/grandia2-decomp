#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern s32 FxMod102Spawn(s32);

void func_01024190(s32 a0) {
    s32 v4;
    s32 v8;
    f32 vC;
    v4 = ((M(s32, a0, 0x118)) + 52);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    if (*(s32 *)v4 <= 0) return;
    switch (*(s32 *)v4) {
    case 1:
        if (M(s32, v4, 0x44) < 0x2800) {
            M(s32, v4, 0x44) = ((M(s32, v4, 0x44)) + 0x800);
        }
        M(f32, v4, 0x8) = (M(f32, v4, 0x8) + M(f32, v4, 0x24));
        M(f32, v4, 0xc) = (M(f32, v4, 0xc) + M(f32, v4, 0x28));
        M(f32, v4, 0x10) = (M(f32, v4, 0x10) + M(f32, v4, 0x2c));
        if (M(s32, v4, 0x4) >= 0) {
            M(s32, v4, 0x44) = 0x9200;
            UnitHitReaction(v8, (((M(s32, v4, 0x20)) + 0x8000) & 0xffff), 0.0f, 3);
            M(f32, v4, 0x14) = M(f32, v4, 0x8);
            M(f32, v4, 0x18) = M(f32, v4, 0xc);
            M(f32, v4, 0x1c) = M(f32, v4, 0x10);
            M(s32, v4, 0x4) = 0;
            (*(s32 *)v4)++;
        }
        break;
    case 2:
        if (M(s32, v4, 0x4) < 49) {
            M(s32, v4, 0x44) = ((M(s32, v4, 0x44)) - 0x1d00);
            vC = njSin(((M(s32, v4, 0x4)) * 0x155));
            M(f32, v4, 0x8) = (((M(f32, v8, 0x80) - M(f32, v4, 0x14)) * vC) + M(f32, v4, 0x14));
            M(f32, v4, 0x10) = (((M(f32, v8, 0x88) - M(f32, v4, 0x1c)) * vC) + M(f32, v4, 0x1c));
            M(f32, v4, 0xc) = ((((M(f32, UnitPartPosition(M(s32, a0, 0x58), 1), 0x4) - M(f32, v4, 0x18)) * vC) + M(f32, v4, 0x18)) + (njSin(((M(s32, v4, 0x4)) * 0x200)) * 3e+02f));
        } else if (M(s32, v4, 0x4) >= 80) {
            (*(s32 *)v4)++;
            M(s32, v4, 0x4) = 0;
        }
        break;
    case 3:
        if (M(s32, v4, 0x4) < 64) {
            vC = njSin(((M(s32, v4, 0x4)) * 0x100));
        } else if (M(s32, v4, 0x4) < 104) {
            vC = 1.0f;
        } else {
            vC = njSin((((M(s32, v4, 0x4)) - 40) * 0x100));
        }
        vC = (vC * vC);
        M(s32, v4, 0x20) = ((s32)(((f32)(M(s32, v4, 0x20))) + (vC * 1024.0f)));
        if (!((M(s32, v4, 0x4)) & 1)) {
            FxMod102Spawn(a0);
        }
        if (M(s32, v4, 0x4) >= 168) {
            *(s32 *)v4 = 0;
        }
        break;
    }
    M(s32, v4, 0x4)++;
}
