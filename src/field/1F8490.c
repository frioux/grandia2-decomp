#include "common.h"

extern volatile s32 D_00239810;

/* Waits a second of frames. */
void func_001F8490(void) {
    s32 end = D_00239810;

    end += 0x3C;
    if (D_00239810 < end) {
        do {
        } while (D_00239810 < end);
    }
}
