#include "common.h"
/* G: 8 */

extern s32 D_004018E0;
extern void iopUpdate();
extern void func_00279E00();
extern void func_0027B068();

s32 sdLoading(void) {
    return D_004018E0;
}

void sdFlush(void) {
    if (D_004018E0 != 0) {
        do {
            iopUpdate();
            func_0027B068();
            func_00279E00();
        } while (D_004018E0 != 0);
    }
}
