#include "common.h"
#include "sd.h"
/* G: 8 */

extern s32 D_00401A44;
extern s32 vblankCount(void); /* vertical blanks since boot */
extern void sdTick(void);

/* Runs the driver's tick once for every vertical blank since the last call. */
void sdUpdate(void) {
    s32 now;
    s32 i;
    s32 n;

    now = vblankCount();
    n = now - D_00401A44;
    if (n > 0) {
        i = n;
        do {
            i--;
            sdTick();
        } while (i != 0);
    }
    D_00401A44 = now;
}
