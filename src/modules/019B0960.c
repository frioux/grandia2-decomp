#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

typedef struct { u8 b[60]; } Block60;

extern u8 btlUnitsPtr[];
extern u8 dbgAiSkillPtr[];
extern u8 btlPhasePtr[];

void func_019B0960(s32 a0) {
    s32 v4;
    s32 v8;
    s32 vC;
    s32 v10;
    s32 v14;
    f32 v18;
    v8 = M(s32, a0, 0x11c);
    switch (*(s32 *)(*(s32 *)btlPhasePtr)) {
    case 128:
        if (((((M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x1c0)) & 1) || ((M(s32, ((*(s32 *)btlUnitsPtr) + 0xba4), 0x1c0)) & 1)) || ((M(s32, ((*(s32 *)btlUnitsPtr) + 0xdf8), 0x1c0)) & 1))) {
            if (M(s32, ((*(s32 *)btlUnitsPtr) + 0xba4), 0x48) < 64) {
                M(s32, v8, 0x24) = 2;
                M(s32, a0, 0x7c) = 0;
            } else {
                M(s32, v8, 0x24) = 2;
                M(s32, a0, 0x7c) = 3;
            }
        } else if (M(s32, ((*(s32 *)btlUnitsPtr) + 0xba4), 0x48) < 64) {
            M(s32, v8, 0x24) = 2;
            M(s32, a0, 0x7c) = 2;
        } else if ((((f32)(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x134))) < (((f32)(M(s32, ((*(s32 *)btlUnitsPtr) + 0x950), 0x130))) * 0.33f))) {
            M(s32, v8, 0x24) = 1;
            M(s32, a0, 0x7c) = 2;
        } else {
            v10 = ((*(s32 *)btlUnitsPtr) + 0x950);
            vC = 0;
            while (vC < 3) {
                if ((((M(s32, v10, 0x208) < 0) || (M(s32, v10, 0x20c) < 0)) || ((M(s32, v10, 0x210) < 0) || (M(s32, v10, 0x214) < 0)))) {
                    break;
                }
                vC = (vC + 1);
                v10 = (v10 + 0x254);
            }
            if (vC < 3) {
                M(s32, v8, 0x24) = 1;
                M(s32, a0, 0x7c) = 1;
            } else {
                M(s32, v8, 0x24) = 0;
                M(s32, a0, 0x7c) = 0;
            }
        }
        v4 = (s32)((u8 *)&((struct { u8 pad[196]; struct { u8 b[6]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x7c)]);
        vC = ((M(s32, a0, 0x120)) + 220);
        v14 = (s32)((u8 *)&((struct { u8 pad[0x280]; struct { u8 b[0x12c]; } e[1]; } *)v8)->e[M(s32, v8, 0x24)]);
        v10 = 0;
        while (v10 < 5) {
            *(*(Block60 **)&vC)++ = *(*(Block60 **)&v14)++;
            v10 = (v10 + 1);
        }
        if (*(s32 *)(*(s32 *)dbgAiSkillPtr) < 5) {
            M(s32, a0, 0x74) = *(s32 *)(*(s32 *)dbgAiSkillPtr);
        } else {
            v14 = (v4 + 1);
            v10 = 0;
            v18 = (((f32)(syRand())) / 32768.0f);
            vC = 0;
            while (vC < 5) {
                v10 = (v10 + (*(s8 *)v14));
                vC = (vC + 1);
                v14 = (v14 + 1);
            }
            v14 = (v14 - 5);
            vC = 0;
            while (vC < 5) {
                v18 = (v18 - (((f32)(*(s8 *)v14)) / ((f32)v10)));
                if (((*(s8 *)v14 == 100) || (v18 <= 0.0f))) {
                    break;
                }
                vC = (vC + 1);
                v14 = (v14 + 1);
            }
            M(s32, a0, 0x74) = vC;
        }
        v14 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        if (!((((M(s16, v14, 0x12) <= 0) || !((M(s16, v14, 0x12) > M(s32, a0, 0x13c)) || ((M(s32, a0, 0x1c0)) & 32))) && ((M(s16, v14, 0x14) <= 0) || !((M(s16, v14, 0x14) > M(s32, a0, 0x144)) || ((M(s32, a0, 0x1c0)) & 64)))) && (M(s32, a0, 0x74) < 5))) {
            M(s32, a0, 0x74) = 0;
            v14 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        }
        M(s32, a0, 0x78) = M(s8, v14, 0x2a);
        switch (((s8)((M(u8, v14, 0x1e)) - 1))) {
        case 7:
        case 9:
        case 11:
            M(s32, a0, 0x58) = *(s32 *)a0;
            break;
        case 0:
        case 1:
        case 2:
        case 10:
            M(s32, a0, 0x58) = AiPickTarget(a0, 1, M(s8, v14, 0x16));
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        default:
            M(s32, a0, 0x58) = AiPickTarget(a0, 0, M(s8, v14, 0x16));
            break;
        }
    }
}
