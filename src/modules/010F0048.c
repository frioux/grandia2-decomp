#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_010F0128();
extern s32 func_010F0B48();

void func_010F0048(s32 a0, s32 a1) {
    switch (a1) {
    case 128:
        M(s32, a0, 0xe8) = func_010F0128;
        break;
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 0:
            M(s32, a0, 0xe8) = func_010F0B48;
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
