#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108074[];
extern u8 D_00108158[];
extern u8 D_001082F8[];
extern u8 D_0010837C[];
extern s32 func_018C0C88(s32);
extern s32 func_018C1750();
extern s32 func_018C1E60();
extern s32 func_018C2068();
extern s32 func_018C2348();
extern s32 func_018C3128();
extern s32 func_018C3B80();
extern s32 func_018C6250();
extern s32 func_018C75D0();
extern s32 func_018C9660();

void func_018C1370(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!((a1 < 64) || !(a1 < 128))) {
        v8 = M(s32, a0, 0x11c);
        if (!((M(s32, a0, 0xc0) != 2) || (M(s32, a0, 0x74) < 5))) {
            if (*(s32 *)v8 == *(s32 *)a0) {
                *(s32 *)v8 = 0;
            }
            func_018C0C88(a0);
        }
        if (a1 == 66) {
            M(s32, v8, 0xc) = 1;
        }
    }
    switch (a1) {
    case 2:
        M(s32, a0, 0xe8) = func_018C3B80;
        vC = ((*(s32 *)D_001082F8) + 0x950);
        v8 = 0;
        while (v8 < 8) {
            if (!(((M(s32, vC, 0x48) < 64) || (*(s32 *)vC == *(s32 *)a0)) || (M(s32, vC, 0x4) == *(s32 *)a0))) {
                M(s32, vC, 0x4) = *(s32 *)a0;
                (*(s32 (**)(s32, s32, s32))D_00108074)(vC, 0x1869f, 0);
                M(s32, vC, 0x4) = 0;
            }
            v8 = (v8 + 1);
            vC = (vC + 0x254);
        }
        break;
    case 64:
        M(s32, a0, 0xe8) = func_018C2068;
        break;
    case 128:
        M(s32, a0, 0xe8) = func_018C1750;
        break;
    case 164:
        M(s32, a0, 0xe8) = func_018C1E60;
        break;
    case 165:
        vC = M(s32, a0, 0x11c);
        v8 = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[*(s32 *)vC]);
        if (*(s32 *)v8 == 4) {
            goto L161;
            L161:;
            switch (M(s32, v8, 0x74)) {
            case 0:
                if (!(*(s32 *)(*(s32 *)D_0010837C))) {
                    M(s32, a0, 0xe8) = func_018C6250;
                } else {
                    M(s32, a0, 0xe8) = func_018C2348;
                }
                break;
            case 1:
                M(s32, a0, 0xe8) = func_018C75D0;
                break;
            default:
                M(s32, a0, 0xe8) = func_018C2348;
                break;
            }
            goto L201; L201:;
        } else {
            switch (*(s32 *)v8) {
            case 5:
            case 6:
                switch (M(s32, v8, 0x74)) {
                case 1:
                    M(s32, a0, 0xe8) = func_018C9660;
                    break;
                default:
                    M(s32, a0, 0xe8) = func_018C3128;
                    break;
                }
                break;
            }
        }
        break;
    default:
        (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
    }
}
