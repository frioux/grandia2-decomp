#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod109AttackProc();

void BtlMod109Command(s32 a0, s32 a1) {
    if (a1 != 165) {
    } else {
        if (M(s32, a0, 0x74)) {
        } else {
            M(s32, a0, 0xe8) = BtlMod109AttackProc;
            goto L32;
        }
        ActionSetHandler(a0, a1);
        goto L32;
        L32:;
        return;
    }
    ActionSetHandler(a0, a1);
}
