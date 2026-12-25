#include "common.h"

extern u32 *D_00820BA8;
extern u32 *D_00820BA0;
extern s32 D_00820BA4;
extern void func_00260428(void);

void func_002604D8(void) {
    if (!((u32)D_00820BA8 & 0xF)) {
        *D_00820BA8++ = 0;
    }
    func_00260428();
    D_00820BA0 = D_00820BA8 - 1;
    D_00820BA4 = 0;
}
