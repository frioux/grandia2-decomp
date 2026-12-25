#include "common.h"

extern void func_00197100(u16, s32);
extern u16 D_00237190;

void func_0019AE00(void) {
    if (D_00237190 != 0) {
        func_00197100(D_00237190, 0);
        D_00237190 = 0;
    }
}
