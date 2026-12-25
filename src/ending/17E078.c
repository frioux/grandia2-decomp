#include "common.h"

extern s32 D_00183234;
extern void func_0017DFC8(void);

void func_0017E078(void) {
    if (D_00183234 == 0) {
        D_00183234 = 1;
        func_0017DFC8();
    }
}
