#include "common.h"
#include "btl_slots.h"

#define M(T, p, o) (((struct { u8 pad[o]; T v; } *)(p))->v)

extern s32 func_010E0188();
extern s32 func_010E0D88();
extern s32 func_010E1758();

void func_010E0088(s32 a0, s32 a1) {
    switch (a1) {
    case 128:
        M(s32, a0, 0xe8) = func_010E0188;
        return;
    case 165:
        switch (M(s32, a0, 0x74)) {
        case 0:
            M(s32, a0, 0xe8) = func_010E0D88;
            break;
        case 1:
            M(s32, a0, 0xe8) = func_010E1758;
            break;
        default:
            ActionSetHandler(a0, a1);
            break;
        }
        return;
    }
    ActionSetHandler(a0, a1);
}
