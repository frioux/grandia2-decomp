#include "common.h"

extern s32 func_0027C250();
extern s32 D_820BB0;

void func_00260F60(s32 arg0) {
    *((s32 *) ((arg0 * 4) + ((u8 *) (&D_820BB0)))) = func_0027C250();
}
