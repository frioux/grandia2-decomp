#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod102Move67Proc();
extern s32 BtlMod102Move68Proc();
extern s32 BtlMod102Move69Proc();
extern s32 BtlMod102Move70Proc();

void BtlMod102Command(s32 a0, s32 a1) {
    switch (a1) {
    case 162:
        switch (M(s32, a0, 0x78)) {
        case 67:
            M(s32, a0, 0xe8) = BtlMod102Move67Proc;
            break;
        case 68:
            M(s32, a0, 0xe8) = BtlMod102Move68Proc;
            break;
        case 69:
            M(s32, a0, 0xe8) = BtlMod102Move69Proc;
            break;
        case 70:
            M(s32, a0, 0xe8) = BtlMod102Move70Proc;
            break;
        default:
            BtlChrStateSetHandler(a0, a1);
        }
        return;
    }
    BtlChrStateSetHandler(a0, a1);
}
