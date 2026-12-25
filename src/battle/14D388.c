#include "common.h"
#include "battle.h"

extern u8 *D_00170900;

void func_0014D388(void) {
    if (D_00170900 != 0) {
        mFree(D_00170900 + 0x74);
    }
}
