#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 BtlMod106Move85Proc();
extern s32 BtlMod106Move86Proc();
extern s32 BtlMod106Move87Proc();
extern s32 BtlMod106Move88Proc();

void BtlMod106Command(s32 a0, s32 a1) {
    switch (a1) {
    case 162:
        switch (M(s32, a0, 0x78)) {
        case 85:
            M(s32, a0, 0xe8) = BtlMod106Move85Proc;
            break;
        case 86:
            M(s32, a0, 0xe8) = BtlMod106Move86Proc;
            break;
        case 87:
            M(s32, a0, 0xe8) = BtlMod106Move87Proc;
            break;
        case 88:
            M(s32, a0, 0xe8) = BtlMod106Move88Proc;
            break;
        default:
            BtlChrStateSetHandler(a0, a1);
        }
        return;
    }
    BtlChrStateSetHandler(a0, a1);
}
