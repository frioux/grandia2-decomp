/* does not assemble: gcc leaves a loop shorter than the assembler allows, the
 * disc's has a nop in it. */
#include "common.h"

/* the same for three binary angles: into -0x8000..0x8000 */
void func_001F2228(s32 *angles) {
    s32 i;

    for (i = 0; i < 3; i++) {
//{
        if (angles[i] > 0) {
            while (angles[i] > 0x8000) {
                angles[i] -= 0x10000;
            }
        } else {
            while (angles[i] < -0x8000) {
                angles[i] += 0x10000;
            }
        }
//|
        if (angles[i] > 0) {
            for (; angles[i] > 0x8000; angles[i] -= 0x10000) {
            }
        } else {
            for (; angles[i] < -0x8000; angles[i] += 0x10000) {
            }
        }
//|
        if (angles[i] > 0) {
            while (angles[i] > 0x8000) {
                angles[i] = angles[i] + 0xFFFF0000;
            }
        } else {
            while (angles[i] < -0x8000) {
                angles[i] = angles[i] + 0x10000;
            }
        }
//}
    }
}
