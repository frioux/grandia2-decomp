/* func_0015FD38 is third-party library code (libgcc2's __do_global_dtors): see THIRD_PARTY.md. */
#include "common.h"
#include "battle.h"

extern s32 ModuleLink();
extern void (**D_001661C0)(void);

s32 ModuleEntry(void) {
    s32 r = ModuleLink();
    __asm__("");
    return r;
}

void func_0015FD38(void) {
    while (*D_001661C0 != 0) {
        ++D_001661C0;
        (*(D_001661C0 - 1))();
    }
}
