/* __do_global_dtors is third-party library code (libgcc2's __do_global_dtors): see THIRD_PARTY.md. */
#include "common.h"
extern void MtxTransform(s32, s32, s32);
extern void (**gDtorNext)(void);

void MtxTransformFull(s32 a, s32 b) {
    MtxTransform(a, b, 1);
}

void func_00185F88(void) {
}

void func_00185F90(void) {
}

void __do_global_dtors(void) {
    while (*gDtorNext != 0) {
        ++gDtorNext;
        (*(gDtorNext - 1))();
    }
}
