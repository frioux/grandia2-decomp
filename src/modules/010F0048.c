#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod10FIdleProc();
extern s32 BtlMod10FMove0Proc();

void BtlMod10FCommand(s32 a0, s32 a1) {
    switch (a1) {
    case 128:
        M(s32, a0, 0xe8) = BtlMod10FIdleProc;
        break;
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 0:
            M(s32, a0, 0xe8) = BtlMod10FMove0Proc;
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
