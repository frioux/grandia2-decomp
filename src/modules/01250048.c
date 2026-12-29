#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod125OtherMoveProc();
extern s32 BtlMod125Move1Proc();
extern s32 BtlMod125Move2Proc();

void BtlMod125Command(s32 a0, s32 a1) {
    switch (a1) {
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 0:
            ActionSetHandler(a0, a1);
            break;
        case 1:
            M(s32, a0, 0xe8) = BtlMod125Move1Proc;
            break;
        case 2:
            M(s32, a0, 0xe8) = BtlMod125Move2Proc;
            break;
        default:
            M(s32, a0, 0xe8) = BtlMod125OtherMoveProc;
            break;
        }
        return;
    }
    ActionSetHandler(a0, a1);
}
