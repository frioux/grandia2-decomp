#include "common.h"

extern s32 movDispActive;
extern s32 movFrameSent;
extern volatile s32 movFrameStarve;
/* G: 8 */

void movDispEnd(void) {
    movDispActive = 0;
    movFrameSent = 0;
    movFrameStarve = 0;
}
