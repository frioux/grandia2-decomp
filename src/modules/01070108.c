#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod107Move160Proc();
extern s32 BtlMod107Move91Proc();
extern s32 BtlMod107Move92Proc();
extern s32 BtlMod107Move93Proc();
extern s32 BtlMod107Move94Proc();

void BtlMod107Command(s32 a0, s32 a1) {
    switch (a1) {
    case 160:
        M(s32, a0, 0xe8) = BtlMod107Move160Proc;
        return;
    case 162:
        switch (M(s32, a0, 0x78)) {
        case 91:
            M(s32, a0, 0xe8) = BtlMod107Move91Proc;
            break;
        case 92:
            M(s32, a0, 0xe8) = BtlMod107Move92Proc;
            break;
        case 93:
            M(s32, a0, 0xe8) = BtlMod107Move93Proc;
            break;
        case 94:
            M(s32, a0, 0xe8) = BtlMod107Move94Proc;
            break;
        default:
            BtlChrStateSetHandler(a0, a1);
        }
        return;
    }
    BtlChrStateSetHandler(a0, a1);
}
