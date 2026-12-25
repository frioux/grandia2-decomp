#include "common.h"

extern u8 D_001008AC[];

void func_01550350(s32 a0) {
    (*(s32 (**)(s32))D_001008AC)((a0 + 0x31c));
}
