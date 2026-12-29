#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod114Move1Proc();

void BtlMod114Command(s32 a0, s32 a1) {
    switch (a1) {
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 1:
            M(s32, a0, 0xe8) = BtlMod114Move1Proc;
            break;
        default:
            ActionSetHandler(a0, a1);
            break;
        }
        return;
    }
    ActionSetHandler(a0, a1);
    return;
}
