#include "common.h"

extern s32 D_001703AC;
extern s32 D_001703B4;

void func_001392D0(void) {
    (*(s32 (**)(s32))0x1008AC)(D_001703AC);
    (*(s32 (**)(s32))0x1008AC)(D_001703B4);
}
