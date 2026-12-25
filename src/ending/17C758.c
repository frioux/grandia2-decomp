#include "common.h"

extern s32 D_00183224;
extern s32 D_00183228;
extern s32 func_0017C640(s32);

s32 func_0017C758(void) {
    if (D_00183224 == 0) {
        return 0;
    }
    D_00183228 = func_0017C640(D_00183224);
}
