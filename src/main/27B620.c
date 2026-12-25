#include "common.h"
/* G: 8 */

extern s32 D_004018E0;
extern void func_00274E10();
extern void func_00279E00();
extern void func_0027B068();

s32 func_0027B620(void) {
    return D_004018E0;
}

void func_0027B628(void) {
    if (D_004018E0 != 0) {
        do {
            func_00274E10();
            func_0027B068();
            func_00279E00();
        } while (D_004018E0 != 0);
    }
}
