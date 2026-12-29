#include "common.h"

extern s16 gFldLensFlareLevel;

s16 FldLensFlareGetLevel(void) {
    return gFldLensFlareLevel;
}

s16 FldLensFlareSetLevel(s16 arg0) {
    if (arg0 < 0) {
        gFldLensFlareLevel = 0;
    } else if (arg0 >= 0x100) {
        gFldLensFlareLevel = 0xFF;
    } else {
        gFldLensFlareLevel = arg0;
    }
    return gFldLensFlareLevel;
}
