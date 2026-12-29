/* __do_global_dtors is third-party library code (libgcc2's __do_global_dtors): see THIRD_PARTY.md. */
#include "common.h"

extern void (**gDtorNext)(void);

/* empty; called once a frame */
void MovieFrameStub(void) {
}

void __do_global_dtors(void) {
    while (*gDtorNext != 0) {
        ++gDtorNext;
        (*(gDtorNext - 1))();
    }
}
