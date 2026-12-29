#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod100Move61Proc();
extern s32 BtlMod100Move62Proc();
extern s32 BtlMod100Move63Proc();
extern s32 BtlMod100Move64Proc();

void BtlMod100Command(s32 a0, s32 a1) {
    switch (a1) {
    case 162:
        switch (M(s32, a0, 0x78)) {
        case 61:
            M(s32, a0, 0xe8) = BtlMod100Move61Proc;
            break;
        case 62:
            M(s32, a0, 0xe8) = BtlMod100Move62Proc;
            break;
        case 63:
            M(s32, a0, 0xe8) = BtlMod100Move63Proc;
            break;
        case 64:
            M(s32, a0, 0xe8) = BtlMod100Move64Proc;
            break;
        default:
            BtlChrStateSetHandler(a0, a1);
        }
        return;
    }
    BtlChrStateSetHandler(a0, a1);
}
