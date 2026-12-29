/* Waiting for the IOP. */
#include "common.h"

void iopBusyWait(void) {
    s32 var_v0;

    var_v0 = 0x270F;
    do {
        var_v0 -= 1;
    } while (var_v0 >= 0);
}
