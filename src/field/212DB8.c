#include "common.h"

extern u8 camField[];
extern s32 D_00249368;

u8 *func_00212DB8(void) {
    return camField;
}

void func_00212DC8(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        D_00249368 |= 1 << arg0;
        return;
    }
    D_00249368 = (s32) (D_00249368 & (~(1 << arg0)));
}
