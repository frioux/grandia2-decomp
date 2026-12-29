#include "common.h"

extern volatile s32 btlVblankCount;
extern volatile s32 D_0016C31C;

void func_001087F0(void) {
    btlVblankCount += 1;
    D_0016C31C += 1;
}
