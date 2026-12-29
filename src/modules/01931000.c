#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { u8 b[60]; } Block60;

extern u8 btlUnitsPtr[];
extern u8 dbgAiSkillPtr[];
extern u8 btlPhasePtr[];
extern u8 btlEnemyAltSetPtr[];

void func_01931000(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    s32 v18;
    f32 v1C;
    v8 = M(s32, a0, 0x11c);
    switch (*(s32 *)(*(s32 *)btlPhasePtr)) {
    case 128:
        if (*(s32 *)(*(s32 *)btlEnemyAltSetPtr)) {
            if (!(M(s32, v8, 0x14) || (M(s32, *(s32 *)btlUnitsPtr, 0x134) > ((M(s32, *(s32 *)btlUnitsPtr, 0x130)) / 2)))) {
                M(s32, v8, 0x14) = 1;
            }
            if (M(s32, v8, 0x14) == 1) {
                M(s32, v8, 0x18) = 0;
                M(s32, a0, 0x74) = 2;
                v14 = ((M(s32, a0, 0x120)) + 220);
                v18 = (s32)((u8 *)&((struct { u8 pad[32]; struct { u8 b[0x12c]; } e[1]; } *)v8)->e[M(s32, v8, 0x18)]);
                v10 = 0;
                while (v10 < 5) {
                    *(*(Block60 **)&v14)++ = *(*(Block60 **)&v18)++;
                    v10 = (v10 + 1);
                }
                M(s32, v8, 0x10) = 0;
                vC = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
                M(s32, a0, 0x78) = M(s8, vC, 0x2a);
                v18 = 0;
                while (v18 < 4) {
                    if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v18]), 0x48) >= 64) break;
                    v18 = (v18 + 1);
                }
                M(s32, a0, 0x58) = v18;
                break;
            }
        }
        if (M(s32, ((*(s32 *)btlUnitsPtr) + 0xba4), 0x48) < 64) {
            if ((((M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x1c0)) & 1) || ((M(s32, ((*(s32 *)btlUnitsPtr) + 0xdf8), 0x1c0)) & 1))) {
                M(s32, v8, 0x18) = 5;
                M(s32, a0, 0x7c) = 2;
            } else if (M(s32, ((*(s32 *)btlUnitsPtr) + 0xdf8), 0x48) < 64) {
                if (M(s32, a0, 0x214) < 0) {
                    M(s32, v8, 0x18) = 4;
                    M(s32, a0, 0x7c) = 3;
                } else {
                    M(s32, v8, 0x18) = 3;
                    M(s32, a0, 0x7c) = 3;
                }
            } else if (M(s32, v8, 0x10)) {
                M(s32, v8, 0x18) = 3;
                M(s32, a0, 0x7c) = 1;
            } else {
                M(s32, v8, 0x18) = 3;
                M(s32, a0, 0x7c) = 0;
            }
        } else if (((((M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x1c0)) & 1) || ((M(s32, ((*(s32 *)btlUnitsPtr) + 0xba4), 0x1c0)) & 1)) || ((M(s32, ((*(s32 *)btlUnitsPtr) + 0xdf8), 0x1c0)) & 1))) {
            M(s32, v8, 0x18) = 2;
            M(s32, a0, 0x7c) = 2;
        } else {
            v10 = 0;
            v14 = 0;
            v18 = 0;
            while (v18 < 4) {
                if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v18]), 0x48) == 160) {
                    v14 = (v14 + 1);
                } else if (M(s32, (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)btlUnitsPtr))[v18]), 0x48) == 161) {
                    v10 = (v10 + 1);
                }
                v18 = (v18 + 1);
            }
            if (v10 > v14) {
                M(s32, v8, 0x18) = 0;
                M(s32, a0, 0x7c) = 1;
            } else if (v14 > 0) {
                M(s32, v8, 0x18) = 1;
                M(s32, a0, 0x7c) = 1;
            } else {
                M(s32, v8, 0x18) = 0;
                M(s32, a0, 0x7c) = 0;
            }
        }
        v4 = (s32)((u8 *)&((struct { u8 pad[196]; struct { u8 b[6]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x7c)]);
        v14 = ((M(s32, a0, 0x120)) + 220);
        v10 = (s32)((u8 *)&((struct { u8 pad[32]; struct { u8 b[0x12c]; } e[1]; } *)v8)->e[M(s32, v8, 0x18)]);
        v18 = 0;
        while (v18 < 5) {
            *(*(Block60 **)&v14)++ = *(*(Block60 **)&v10)++;
            v18 = (v18 + 1);
        }
        M(s32, v8, 0x10) = 0;
        if (*(s32 *)(*(s32 *)dbgAiSkillPtr) < 5) {
            M(s32, a0, 0x74) = *(s32 *)(*(s32 *)dbgAiSkillPtr);
        } else {
            v18 = (v4 + 1);
            v14 = 0;
            v1C = (((f32)(syRand())) / 32768.0f);
            v10 = 0;
            while (v10 < 5) {
                v14 = (v14 + (*(s8 *)v18));
                v10 = (v10 + 1);
                v18 = (v18 + 1);
            }
            v18 = (v18 - 5);
            v10 = 0;
            while (v10 < 5) {
                v1C = (v1C - (((f32)(*(s8 *)v18)) / ((f32)v14)));
                if (((*(s8 *)v18 == 100) || (v1C <= 0.0f))) {
                    break;
                }
                v10 = (v10 + 1);
                v18 = (v18 + 1);
            }
            M(s32, a0, 0x74) = v10;
        }
        v18 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        if (!((((M(s16, v18, 0x12) <= 0) || !((M(s16, v18, 0x12) > M(s32, a0, 0x13c)) || ((M(s32, a0, 0x1c0)) & 32))) && ((M(s16, v18, 0x14) <= 0) || !((M(s16, v18, 0x14) > M(s32, a0, 0x144)) || ((M(s32, a0, 0x1c0)) & 64)))) && (M(s32, a0, 0x74) < 5))) {
            M(s32, a0, 0x74) = 0;
            v18 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        }
        M(s32, a0, 0x78) = M(s8, v18, 0x2a);
        switch (((s8)((M(u8, v18, 0x1e)) - 1))) {
        case 7:
        case 9:
        case 11:
            M(s32, a0, 0x58) = *(s32 *)a0;
            break;
        case 0:
        case 1:
        case 2:
        case 10:
            M(s32, a0, 0x58) = AiPickTarget(a0, 1, M(s8, v18, 0x16));
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        default:
            M(s32, a0, 0x58) = AiPickTarget(a0, 0, M(s8, v18, 0x16));
            break;
        }
    }
}
