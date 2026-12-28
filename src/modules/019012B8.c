#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern u8 D_001082F8[];
extern s32 func_01900C18(s32, s32);
extern s32 func_01901608();
extern s32 func_01901D20();
extern s32 func_01901F28();
extern s32 func_01902208();
extern s32 func_01902788();
extern s32 func_01903650();
extern s32 func_01903D28();
extern s32 func_01904A30();
extern s32 func_01907160();
extern s32 func_01909378();
extern s32 func_0190AB10();
extern s32 func_0190BA50();

void func_019012B8(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!(((a1 < 64) || !(a1 < 128)) || ((M(s32, a0, 0xc0) != 2) || (M(s32, a0, 0x74) < 5)))) {
        v8 = M(s32, a0, 0x11c);
        if (*(s32 *)v8 == *(s32 *)a0) {
            *(s32 *)v8 = 0;
        }
        func_01900C18(a0, 1);
    }
    switch (a1) {
    case 2:
        M(s32, a0, 0xe8) = func_01904A30;
        break;
    case 64:
        M(s32, a0, 0xe8) = func_01901F28;
        break;
    case 128:
        M(s32, a0, 0xe8) = func_01901608;
        break;
    case 164:
        M(s32, a0, 0xe8) = func_01901D20;
        break;
    case 165:
        v8 = M(s32, a0, 0x11c);
        vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[*(s32 *)v8]);
        if (*(s32 *)vC == 4) {
            goto L104;
            L104:;
            switch (M(s32, vC, 0x74)) {
            case 0:
                M(s32, a0, 0xe8) = func_01902208;
                break;
            case 1:
                M(s32, a0, 0xe8) = func_01907160;
                break;
            case 2:
                M(s32, a0, 0xe8) = func_01909378;
                break;
            case 3:
                M(s32, a0, 0xe8) = func_0190AB10;
                break;
            default:
                M(s32, a0, 0xe8) = func_01902788;
                break;
            }
            goto L156; L156:;
        } else {
            switch (*(s32 *)vC) {
            case 5:
            case 6:
                switch (M(s32, vC, 0x74)) {
                case 0:
                    M(s32, a0, 0xe8) = func_01903650;
                    break;
                case 1:
                    M(s32, a0, 0xe8) = func_0190BA50;
                    break;
                default:
                    M(s32, a0, 0xe8) = func_01903D28;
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
