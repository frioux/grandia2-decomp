/* score 60: the delay slot of the first status test takes the frame load where
 * the disc has the constant. */
#include "common.h"

extern volatile s32 movDispActive, movVblankCount, movOddField, movFrameStarve, movFrameSent, movFrameCount;
extern s32 movPaused;
extern char movVoBuf[];
extern s32 *voBufGetTag(const char *, s32 *);

/* G: 8 */
s32 movVblank(s32 flag) {
    s32 frame;
    s32 *slot;

    movOddField = flag & 1;
    if (movDispActive == 0) {
        return 0;
    }
    movVblankCount++;
    slot = voBufGetTag(movVoBuf, &frame);
    if (slot == 0) {
        movFrameStarve++;
        return 0;
    }
    if (movPaused != 0) {
        return frame;
    }
    if (movOddField == 0 && *slot == 2) {
        s32 ret = frame;
        *slot = 1;
        return ret;
    }
    if (movOddField != 0 && *slot == 1) {
        if (movPaused == 0) {
            movFrameCount++;
        }
        *slot = 0;
        movFrameSent = 1;
        return frame;
    }
    movFrameStarve = 0;
    return 0;
}
