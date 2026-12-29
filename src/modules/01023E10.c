#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { s32 w[13]; } Block52;

extern u8 btlUnitsPtr[];

void func_01023E10(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10[4];
    v4 = ((M(s32, a0, 0x118)) + 52);
    v8 = M(s32, a0, 0x120);
    vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    *(s32 *)v4 = 1;
    v10[0] = M(s32, v8, 0x28);
    M(Block52, v4, 48) = *(Block52 *)(ModelNodeGet(M(s32, a0, 0x20), ((u8 *)v10)));
    M(s32, v4, 0x60) = 0;
    M(s32, v4, 0x30) = ((M(s32, v4, 0x30)) & 0xfffffff8);
    M(s32, v4, 0x44) = M(s32, v4, 0x48) = M(s32, v4, 0x4c) = 0;
    ModelToggleNodeHidden(M(s32, a0, 0x20), M(s32, v8, 0x28));
    v10[1] = UnitPartPosition(*(s32 *)a0, M(s32, v8, 0x28));
    M(f32, v4, 0x8) = *(f32 *)v10[1];
    M(f32, v4, 0xc) = M(f32, v10[1], 0x4);
    M(f32, v4, 0x10) = M(f32, v10[1], 0x8);
    M(s32, v4, 0x20) = ((s32)((((double)(atan2f((M(f32, vC, 0x80) - M(f32, v4, 0x8)), (M(f32, vC, 0x88) - M(f32, v4, 0x10))))) * 65536.0) / 6.283184));
    v10[1] = UnitPartPosition(M(s32, a0, 0x58), 1);
    M(f32, v4, 0x24) = (*(f32 *)v10[1] - M(f32, v4, 0x8));
    M(f32, v4, 0x28) = (M(f32, v10[1], 0x4) - M(f32, v4, 0xc));
    M(f32, v4, 0x2c) = (M(f32, v10[1], 0x8) - M(f32, v4, 0x10));
    njUnitVector((v4 + 36));
    M(f32, v4, 0x24) = (M(f32, v4, 0x24) * 3e+01f);
    M(f32, v4, 0x28) = (M(f32, v4, 0x28) * 3e+01f);
    M(f32, v4, 0x2c) = (M(f32, v4, 0x2c) * 3e+01f);
    M(s32, v4, 0x4) = ((s32)((-(njDistanceP2P((v4 + 8), v10[1]) - M(f32, vC, 0x70))) * 0.033333335f));
}
