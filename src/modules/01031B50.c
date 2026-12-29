#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod103Move68Proc();
extern s32 BtlMod103Move133Proc();
extern s32 BtlMod103Move134Proc();
extern s32 BtlMod103Move73Proc();
extern s32 BtlMod103Move74Proc();
extern s32 BtlMod103Move75Proc();
extern s32 BtlMod103Move76Proc();
extern s32 BtlMod103Move77Proc();
extern s32 BtlMod103Move78Proc();
extern s32 BtlMod103Move101Proc();
extern s32 BtlMod103Move166Proc();
extern s32 BtlMod103Move167Proc();

void BtlMod103Command(s32 a0, s32 a1) {
    switch (a1) {
    case 68:
        M(s32, a0, 0xe8) = BtlMod103Move68Proc;
        break;
    case 133:
        M(s32, a0, 0xe8) = BtlMod103Move133Proc;
        break;
    case 134:
        M(s32, a0, 0xe8) = BtlMod103Move134Proc;
        break;
    case 162:
        switch (M(s32, a0, 0x78)) {
        case 101:
            M(s32, a0, 0xe8) = BtlMod103Move101Proc;
            break;
        case 73:
            M(s32, a0, 0xe8) = BtlMod103Move73Proc;
            break;
        case 74:
            M(s32, a0, 0xe8) = BtlMod103Move74Proc;
            break;
        case 75:
            M(s32, a0, 0xe8) = BtlMod103Move75Proc;
            break;
        case 76:
            M(s32, a0, 0xe8) = BtlMod103Move76Proc;
            break;
        case 77:
            M(s32, a0, 0xe8) = BtlMod103Move77Proc;
            break;
        case 78:
            M(s32, a0, 0xe8) = BtlMod103Move78Proc;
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
            BtlChrStateSetHandler(a0, a1);
        }
        break;
    case 166:
        M(s32, a0, 0xe8) = BtlMod103Move166Proc;
        break;
    case 167:
        M(s32, a0, 0xe8) = BtlMod103Move167Proc;
        break;
    default:
        BtlChrStateSetHandler(a0, a1);
    }
}
