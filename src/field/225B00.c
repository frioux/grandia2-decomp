#include "common.h"

extern s32 gFldSkyOn;
extern s32 D_0023B2A8;

s32 *FldSkyParamsGet(void) {
    if (gFldSkyOn == 1) {
        return &D_0023B2A8;
    }
    return 0;
}
