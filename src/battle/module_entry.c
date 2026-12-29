/* The first function of a battle module once it is loaded. */
#include "common.h"

extern s32 ModuleLink();

s32 ModuleEntry(void) {
    s32 r = ModuleLink();
    __asm__("");
    return r;
}
