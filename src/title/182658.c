#include "common.h"

extern void func_00179B70(s32);
extern s32 D_00187C1C;
extern void *D_00187C6C;

void func_00182658(void) {
    if ((*((s32 *) (((u8 *) D_00187C6C) + 0x10))) & 0x10) {
        func_00179B70(1);
        if (D_00187C1C != 0) {
            D_00187C1C -= 1;
        }
    }
    if ((*((s32 *) (((u8 *) D_00187C6C) + 0x10))) & 0x20) {
        func_00179B70(1);
        if (D_00187C1C < 3) {
            D_00187C1C += 1;
        }
    }
}
