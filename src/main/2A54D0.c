/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void func_002A53B0(u32, u32);
void func_002A54D0(u32 arg0, u32 arg1) {
    func_002A53B0(arg0 & 0xFFFFFFC0, arg1 & 0xFFFFFFC0);
}
