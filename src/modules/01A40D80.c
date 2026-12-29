#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 btlActingUnitPtr[];
extern u8 btlPhasePtr[];
extern u8 gSpecialBattlePtr[];

void func_01A40D80(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 pad14;
    s32 pad18;
    s32 pad1C;
    f32 v20[4];
    v4 = M(s32, a0, 0x120);
    v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[M(s32, a0, 0x58)]);
    switch (M(s32, a0, 0x54)) {
    case 0:
        if (M(s32, a0, 0x28) != M(s32, v4, 0x28)) {
            M(s32, a0, 0x28) = M(s32, v4, 0x28);
            M(s32, a0, 0x2c) = M(s32, v4, 0x3c);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x50);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
        }
        vC = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)]);
        M(f32, a0, 0xcc) = (1.0f / ((f32)(M(s16, vC, 0x26))));
        if (!(M(s8, vC, 0x1f))) {
            M(s32, a0, 0x28) = M(s32, v4, 0x30);
            M(s32, a0, 0x2c) = M(s32, v4, 0x44);
            M(s32, a0, 0x30) = M(s32, a0, 0x34) = M(s32, v4, 0x58);
            M(f32, a0, 0x38) = M(f32, a0, 0x40) = 0.0f;
            M(f32, a0, 0x44) = (((f32)((u32)(M(s32, M(s32, a0, 0x28), 0x4)))) - 1.0f);
            FxCastAuraStart(a0);
        }
        vC = M(s32, a0, 0x11c);
        *(s32 *)vC = M(s32, a0, 0xa8);
        M(s32, a0, 0x54)++;
    case 1:
        if (*(s32 *)(*(s32 *)btlPhasePtr) == 128) {
            vC = M(s32, a0, 0xa8);
            v10 = M(s32, a0, 0x11c);
            M(s32, a0, 0xa8) = *(s32 *)v10;
            M(s32, a0, 0x6c)--;
            if ((BtlUnitMoveToward(a0, (a0 + 140), ((((f32)(M(s32, a0, 0x15c))) * 9.6f) * (*(s32 *)(*(s32 *)btlActingUnitPtr) == 12 ? M(f32, a0, 0x24c) : 0.01f)), 1e+01f, 3) || (M(s32, a0, 0x6c) <= 0))) {
                if (*(s32 *)(*(s32 *)gSpecialBattlePtr) < 101) {
                    BtlFindOpenSpots(((u8 *)v20), 1);
                    M(f32, a0, 0x8c) = v20[0];
                    M(f32, a0, 0x94) = v20[1];
                }
                M(s32, a0, 0x6c) = M(s32, a0, 0x200);
            }
            *(s32 *)v10 = M(s32, a0, 0xa8);
            M(s32, a0, 0xa8) = vC;
        }
        v10 = M(s32, a0, 0x58);
        M(s32, a0, 0x58) = AiPickTarget(a0, 0, 0x1004);
        BtlUnitTurnToTargetAt(a0, 32, 0x200);
        M(s32, a0, 0x58) = v10;
        if (M(f32, a0, 0xc8) <= 0.0f) {
            v10 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)v4)->e[M(s32, a0, 0x74)]);
            M(f32, a0, 0xc8) = M(f32, a0, 0xcc) = 0.0f;
            BtlUnitSetState(a0, 165);
        }
        break;
    }
}
