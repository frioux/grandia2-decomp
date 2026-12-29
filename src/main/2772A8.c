#include "common.h"

extern void voBufDecCount(s32 *);
extern s32 movVoBuf[];
extern volatile s32 movFrameSent;
extern volatile s32 movDispActive;
extern volatile s32 movVblankCount;
extern volatile s32 movFrameStarve;
/* G: 8 */

s32 movReleaseFrame(void) {
    if (movFrameSent != 0) {
        voBufDecCount(&movVoBuf[0]);
        movFrameSent = 0;
    }
    return 0;
}

s32 movIsFrameSent(void) {
    return movFrameSent;
}

void movDispStart(void) {
    movDispActive = 1;
    movVblankCount = 0;
    movFrameStarve = 0;
}
