#include "common.h"
#include "sd.h"
/* G: 8 */

extern s32 sndLastVblank;
extern s32 vblankCount(void); /* vertical blanks since boot */
extern void sdTick(void);

/* Runs the driver's tick once for every vertical blank since the last call. */
void sdUpdate(void) {
    s32 now;
    s32 i;
    s32 n;

    now = vblankCount();
    n = now - sndLastVblank;
    if (n > 0) {
        i = n;
        do {
            i--;
            sdTick();
        } while (i != 0);
    }
    sndLastVblank = now;
}
