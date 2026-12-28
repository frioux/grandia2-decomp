/* func_0017DF70 is third-party library code (libgcc2's __do_global_dtors): see THIRD_PARTY.md. */
#include "common.h"

extern void func_0017D920(s32, s32, s32);
extern void (**D_00182EA0)(void);

void func_0017DF58(s32 a0, s32 a1) {
    func_0017D920(a0, a1, 1);
}

void func_0017DF60(void) {
}

void func_0017DF68(void) {
}

void func_0017DF70(void) {
    while (*D_00182EA0 != 0) {
        ++D_00182EA0;
        (*(D_00182EA0 - 1))();
    }
}
