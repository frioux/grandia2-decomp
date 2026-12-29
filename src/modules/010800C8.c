#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod108Move97Proc();
extern s32 BtlMod108Move98Proc();
extern s32 BtlMod108Move99Proc();
extern s32 BtlMod108Move100Proc();

void BtlMod108Command(s32 a0, s32 a1) {
    switch (a1) {
    case 162:
        switch (M(s32, a0, 0x78)) {
        case 97:
            M(s32, a0, 0xe8) = BtlMod108Move97Proc;
            break;
        case 98:
            M(s32, a0, 0xe8) = BtlMod108Move98Proc;
            break;
        case 99:
            M(s32, a0, 0xe8) = BtlMod108Move99Proc;
            break;
        case 100:
            M(s32, a0, 0xe8) = BtlMod108Move100Proc;
            break;
        default:
            BtlChrStateSetHandler(a0, a1);
        }
        return;
    }
    BtlChrStateSetHandler(a0, a1);
}
