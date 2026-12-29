#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod10EIdleProc();
extern s32 BtlMod10EMove0Proc();
extern s32 BtlMod10EMove1Proc();

void BtlMod10ECommand(s32 a0, s32 a1) {
    switch (a1) {
    case 128:
        M(s32, a0, 0xe8) = BtlMod10EIdleProc;
        return;
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 0:
            M(s32, a0, 0xe8) = BtlMod10EMove0Proc;
            break;
        case 1:
            M(s32, a0, 0xe8) = BtlMod10EMove1Proc;
            break;
        default:
            ActionSetHandler(a0, a1);
            break;
        }
        return;
    }
    ActionSetHandler(a0, a1);
}
