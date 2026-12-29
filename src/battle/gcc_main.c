/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"
#include "battle.h"
#include "btl_actor.h"

extern s32 gMainInitialized;
extern void BtlDoGlobalCtors(void);

void BtlGccMain(void) {
    if (gMainInitialized == 0) {
        gMainInitialized = 1;
        BtlDoGlobalCtors();
    }
}
