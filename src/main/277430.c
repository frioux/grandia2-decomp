#include "common.h"
/* G: 8 */

extern s32 movFrameCount;

void movPlayerGetTime(s32 *arg0, s32 *arg1) {
    *arg0 = movFrameCount;
    *arg1 = 0x1E;
}
