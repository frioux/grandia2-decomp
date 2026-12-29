#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod11BIdleProc();
extern s32 BtlMod11BCommand65Proc();
extern s32 BtlMod11BMove0Proc();
extern s32 BtlMod11BMove1Proc();
extern s32 BtlMod11BMove2Proc();

void BtlMod11BCommand(s32 a0, s32 a1) {
    switch (a1) {
    case 128:
        M(s32, a0, 0xe8) = BtlMod11BIdleProc;
        break;
    case 65:
        M(s32, a0, 0xe8) = BtlMod11BCommand65Proc;
        break;
    case 66:
        M(s32, a0, 0xe8) = BtlMod11BCommand65Proc;
        break;
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 0:
            M(s32, a0, 0xe8) = BtlMod11BMove0Proc;
            break;
        case 1:
            M(s32, a0, 0xe8) = BtlMod11BMove1Proc;
            break;
        case 2:
            M(s32, a0, 0xe8) = BtlMod11BMove2Proc;
            break;
        default:
            ActionSetHandler(a0, a1);
            break;
        }
        break;
    default:
        ActionSetHandler(a0, a1);
    }
}
