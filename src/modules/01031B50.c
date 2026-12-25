#include "common.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern u8 D_00108164[];
extern s32 func_01031D88();
extern s32 func_010330C8();
extern s32 func_01034148();
extern s32 func_01035328();
extern s32 func_01037A00();
extern s32 func_0103A358();
extern s32 func_0103C440();
extern s32 func_0103E1E8();
extern s32 func_0103F9F0();
extern s32 func_01041460();
extern s32 func_01041D80();
extern s32 func_01043FF0();

void func_01031B50(s32 a0, s32 a1) {
    switch (a1) {
    case 68:
        M(s32, a0, 0xe8) = func_01031D88;
        break;
    case 133:
        M(s32, a0, 0xe8) = func_010330C8;
        break;
    case 134:
        M(s32, a0, 0xe8) = func_01034148;
        break;
    case 162:
        switch (M(s32, a0, 0x78)) {
        case 101:
            M(s32, a0, 0xe8) = func_01041460;
            break;
        case 73:
            M(s32, a0, 0xe8) = func_01035328;
            break;
        case 74:
            M(s32, a0, 0xe8) = func_01037A00;
            break;
        case 75:
            M(s32, a0, 0xe8) = func_0103A358;
            break;
        case 76:
            M(s32, a0, 0xe8) = func_0103C440;
            break;
        case 77:
            M(s32, a0, 0xe8) = func_0103E1E8;
            break;
        case 78:
            M(s32, a0, 0xe8) = func_0103F9F0;
            break;
        case 79:
        case 80:
        case 81:
        case 82:
        case 83:
        case 84:
        case 85:
        case 86:
        case 87:
        case 88:
        case 89:
        case 90:
        case 91:
        case 92:
        case 93:
        case 94:
        case 95:
        case 96:
        case 97:
        case 98:
        case 99:
        case 100:
        default:
            (*(s32 (**)(s32, s32))D_00108164)(a0, a1);
        }
        break;
    case 166:
        M(s32, a0, 0xe8) = func_01041D80;
        break;
    case 167:
        M(s32, a0, 0xe8) = func_01043FF0;
        break;
    default:
        (*(s32 (**)(s32, s32))D_00108164)(a0, a1);
    }
}
