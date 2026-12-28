#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108158[];
extern u8 D_001082F8[];
extern u8 D_0010837C[];
extern s32 func_018711E8(s32);
extern s32 func_01871D28();
extern s32 func_01872110();
extern s32 func_01872318();
extern s32 func_018725F8();
extern s32 func_01872FB8();
extern s32 func_018742B8();
extern s32 func_01875AF0();
extern s32 func_01878338();
extern s32 func_0187A150();
extern s32 func_0187AD30();
extern s32 func_0187CCA8();
extern s32 func_0187D938();
extern s32 func_0187FFA8();

void func_018718F8(s32 a0, s32 a1) {
    s32 v8;
    s32 vC;
    if (!(((a1 < 64) || !(a1 < 128)) || ((M(s32, a0, 0xc0) != 2) || (M(s32, a0, 0x74) < 5)))) {
        v8 = M(s32, a0, 0x11c);
        if (*(s32 *)v8 == *(s32 *)a0) {
            *(s32 *)v8 = 0;
        }
        func_018711E8(a0);
    }
    switch (a1) {
    case 2:
        M(s32, a0, 0xe8) = func_0187D938;
        return;
    case 64:
        M(s32, a0, 0xe8) = func_01872318;
        return;
    case 128:
        M(s32, a0, 0xe8) = func_01871D28;
        return;
    case 164:
        M(s32, a0, 0xe8) = func_01872110;
        return;
    case 165:
        v8 = M(s32, a0, 0x11c);
        vC = (s32)((u8 *)&((struct { u8 b[0x254]; } *)(*(s32 *)D_001082F8))[*(s32 *)v8]);
        if (*(s32 *)vC == 4) {
            goto L103;
            L103:;
            switch (M(s32, vC, 0x74)) {
            case 0:
                M(s32, a0, 0xe8) = func_018725F8;
                break;
            case 1:
                if (!(*(s32 *)(*(s32 *)D_0010837C))) {
                    M(s32, a0, 0xe8) = func_018742B8;
                } else {
                    M(s32, a0, 0xe8) = func_01872FB8;
                }
                break;
            case 2:
                M(s32, a0, 0xe8) = func_01875AF0;
                break;
            case 3:
                M(s32, a0, 0xe8) = func_01878338;
                break;
            default:
                M(s32, a0, 0xe8) = func_01872FB8;
                break;
            }
            goto L166; L166:;
        } else {
            switch (*(s32 *)vC) {
            case 5:
                switch (M(s32, vC, 0x74)) {
                case 1:
                    M(s32, a0, 0xe8) = func_0187FFA8;
                    M(s32, v8, 0xc) = 1;
                    break;
                default:
                    M(s32, a0, 0xe8) = func_0187A150;
                    break;
                }
                break;
            case 6:
                switch (M(s32, vC, 0x74)) {
                case 1:
                    M(s32, a0, 0xe8) = func_0187FFA8;
                    M(s32, v8, 0x10) = 1;
                    break;
                default:
                    M(s32, a0, 0xe8) = func_0187A150;
                    break;
                }
                break;
            case 7:
                switch (M(s32, vC, 0x74)) {
                case 0:
                    M(s32, a0, 0xe8) = func_0187AD30;
                    break;
                default:
                    M(s32, a0, 0xe8) = func_0187CCA8;
                    break;
                }
                break;
            }
        }
        return;
    }
    (*(s32 (**)(s32, s32))D_00108158)(a0, a1);
}
