#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_001081A8[];
extern u8 D_00108360[];
extern u8 D_00108368[];

void func_01820F10(s32 a0) {
    s32 pad4;
    s32 v8;
    switch (*(s32 *)(*(s32 *)D_00108368)) {
    case 128:
        if (*(s32 *)(*(s32 *)D_00108360) < 5) {
            M(s32, a0, 0x74) = *(s32 *)(*(s32 *)D_00108360);
        } else {
            switch (M(s32, M(s32, a0, 0x11c), 0x110)) {
            case 0:
                M(s32, a0, 0x74) = 1;
                break;
            case 1:
                M(s32, a0, 0x74) = 0;
                break;
            case 2:
                M(s32, a0, 0x74) = 2;
                break;
            default:
                M(s32, a0, 0x74) = 3;
                break;
            }
            M(s32, M(s32, a0, 0x11c), 0x110)++;
        }
        v8 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        if (!((((M(s16, v8, 0x12) <= 0) || !((M(s16, v8, 0x12) > M(s32, a0, 0x13c)) || ((M(s32, a0, 0x1c0)) & 32))) && ((M(s16, v8, 0x14) <= 0) || !((M(s16, v8, 0x14) > M(s32, a0, 0x144)) || ((M(s32, a0, 0x1c0)) & 64)))) && (M(s32, a0, 0x74) < 5))) {
            M(s32, a0, 0x74) = 0;
            v8 = (s32)((u8 *)&((struct { u8 pad[220]; struct { u8 b[60]; } e[1]; } *)(M(s32, a0, 0x120)))->e[M(s32, a0, 0x74)]);
        }
        M(s32, a0, 0x78) = M(s8, v8, 0x2a);
        switch (((s8)((M(u8, v8, 0x1e)) - 1))) {
        case 7:
        case 9:
        case 11:
            M(s32, a0, 0x58) = *(s32 *)a0;
            break;
        case 0:
        case 1:
        case 2:
        case 10:
            M(s32, a0, 0x58) = (*(s32 (**)(s32, s32, s32))D_001081A8)(a0, 1, M(s8, v8, 0x16));
            break;
        case 3:
        case 4:
        case 5:
        case 6:
        case 8:
        default:
            M(s32, a0, 0x58) = (*(s32 (**)(s32, s32, s32))D_001081A8)(a0, 0, M(s8, v8, 0x16));
            break;
        }
    }
}
