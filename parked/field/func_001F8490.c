// score about 630: the disc reads the counter twice before adding 60
#include "common.h"

extern volatile s32 D_00239810;

/* waits a second, by the vertical blank counter */
void func_001F8490(void) {
    s32 until = D_00239810 + 60;

    while (D_00239810 < until) {
    }
}
