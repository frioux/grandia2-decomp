#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 btlUnitsPtr[];
extern u8 dbgAiSkillPtr[];
extern u8 btlPhasePtr[];

void func_019F1410(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    s32 v1C;
    s32 v20;
    f32 v24;
    switch (*(s32 *)(*(s32 *)btlPhasePtr)) {
    case 128:
        v8 = 0;
        vC = M(s32, a0, 0x11c);
        if (M(s32, a0, 0x214) < -2) {
            v8 = 1;
        } else if ((((((M(s32, a0, 0x208)) + (M(s32, a0, 0x20c))) + (M(s32, a0, 0x210))) + (M(s32, a0, 0x214))) >= 14)) {
            v8 = 1;
        }
        if (!v8) {
            v14 = *(s32 *)btlUnitsPtr;
            v18 = 0;
            v1C = 0;
            v10 = 0;
            while (v10 < 4) {
                if (M(s32, v14, 0x48) >= 64) {
                    if (M(s32, v14, 0x208) >= 5) {
                        v8 = 1;
                        break;
                    }
                    v18 = (v18 + ((((M(s32, v14, 0x208)) + (M(s32, v14, 0x20c))) + (M(s32, v14, 0x210))) + (M(s32, v14, 0x214))));
                    v1C = (v1C + 1);
                }
                v10 = (v10 + 1);
                v14 = (v14 + 0x254);
            }
            if (((v1C * 10) <= v18)) {
                v8 = 1;
            }
        }
        if (!v8) {
            v18 = *(s32 *)btlUnitsPtr;
            v14 = 0;
            v10 = 0;
            v20 = 0;
            v1C = 0;
            while (v1C < 4) {
                if (M(s32, v18, 0x48) >= 64) {
                    v14 = (v14 + (M(s32, v18, 0x20c)));
                    v10 = (v10 + ((((M(s32, v18, 0x208)) + (M(s32, v18, 0x20c))) + (M(s32, v18, 0x210))) + (M(s32, v18, 0x214))));
                    v20 = (v20 + 1);
                }
                v1C = (v1C + 1);
                v18 = (v18 + 0x254);
            }
            if (!((v20 * (-3)) < v14) || !((v20 * (-10)) < v10)) {
                v8 = 1;
            }
        }
        if (v8 == 1) {
            M(s32, a0, 0x7c) = 3;
        } else {
            if (M(s32, ((*(s32 *)btlUnitsPtr) + 0xba4), 0x48) < 64) {
                M(s32, a0, 0x7c) = 2;
            }
            if (!(!(M(s32, ((*(s32 *)btlUnitsPtr) + 0xdf8), 0x48) < 64) || !(M(s32, ((*(s32 *)btlUnitsPtr) + 0x104c), 0x48) < 64))) {
                M(s32, a0, 0x7c) = 1;
            } else {
                M(s32, a0, 0x7c) = 0;
            }
        }
        v4 = (s32)((u8 *)&((struct { u8 pad[196]; struct { u8 b[6]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x7c)]);
        if (*(s32 *)(*(s32 *)dbgAiSkillPtr) < 5) {
            M(s32, a0, 0x74) = *(s32 *)(*(s32 *)dbgAiSkillPtr);
        } else {
            v20 = (v4 + 1);
            v1C = 0;
            v24 = (((f32)(syRand())) / 32768.0f);
            v18 = 0;
            while (v18 < 5) {
                v1C = (v1C + (*(s8 *)v20));
                v18 = (v18 + 1);
                v20 = (v20 + 1);
            }
            v20 = (v20 - 5);
            v18 = 0;
            while (v18 < 5) {
                v24 = (v24 - (((f32)(*(s8 *)v20)) / ((f32)v1C)));
                if (((*(s8 *)v20 == 100) || (v24 <= 0.0f))) {
                    break;
                }
                v18 = (v18 + 1);
                v20 = (v20 + 1);
            }
            M(s32, a0, 0x74) = v18;
        }
        v20 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        if (!((((M(s16, v20, 0x12) <= 0) || !((M(s16, v20, 0x12) > M(s32, a0, 0x13c)) || ((M(s32, a0, 0x1c0)) & 32))) && ((M(s16, v20, 0x14) <= 0) || !((M(s16, v20, 0x14) > M(s32, a0, 0x144)) || ((M(s32, a0, 0x1c0)) & 64)))) && (M(s32, a0, 0x74) < 5))) {
            M(s32, a0, 0x74) = 0;
            v20 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        }
        M(s32, a0, 0x78) = M(s8, v20, 0x2a);
        switch (((s8)((M(u8, v20, 0x1e)) - 1))) {
        case 7:
        case 9:
        case 11:
            M(s32, a0, 0x58) = *(s32 *)a0;
            break;
        case 0:
        case 1:
        case 2:
        case 10:
            M(s32, a0, 0x58) = AiPickTarget(a0, 1, M(s8, v20, 0x16));
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        default:
            M(s32, a0, 0x58) = AiPickTarget(a0, 0, M(s8, v20, 0x16));
            break;
        }
    }
}
