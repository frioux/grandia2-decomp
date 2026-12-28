/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

void func_002A5278(u32, u32);
void func_002A5398(u32 arg0, u32 arg1) {
    func_002A5278(arg0 & 0xFFFFFFC0, arg1 & 0xFFFFFFC0);
}
