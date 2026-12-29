/* __do_global_dtors is third-party library code (libgcc2's __do_global_dtors): see THIRD_PARTY.md. */
#include "common.h"

extern void MtxTransform(s32, s32, s32);
extern void (**gDtorNext)(void);

void MtxTransformFull(s32 a0, s32 a1) {
    MtxTransform(a0, a1, 1);
}

void func_0017DF60(void) {
}

void func_0017DF68(void) {
}

void __do_global_dtors(void) {
    while (*gDtorNext != 0) {
        ++gDtorNext;
        (*(gDtorNext - 1))();
    }
}
