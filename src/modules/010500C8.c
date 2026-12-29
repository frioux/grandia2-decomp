#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod105Move79Proc();
extern s32 BtlMod105Move80Proc();
extern s32 BtlMod105Move81Proc();
extern s32 BtlMod105Move82Proc();

void BtlMod105Command(s32 a0, s32 a1) {
    switch (a1) {
    case 162:
        switch (M(s32, a0, 0x78)) {
        case 79:
            M(s32, a0, 0xe8) = BtlMod105Move79Proc;
            break;
        case 80:
            M(s32, a0, 0xe8) = BtlMod105Move80Proc;
            break;
        case 81:
            M(s32, a0, 0xe8) = BtlMod105Move81Proc;
            break;
        case 82:
            M(s32, a0, 0xe8) = BtlMod105Move82Proc;
            break;
        default:
            BtlChrStateSetHandler(a0, a1);
        }
        return;
    }
    BtlChrStateSetHandler(a0, a1);
}
