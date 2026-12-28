/* score 60: the delay slot of the first status test takes the frame load where
 * the disc has the constant. */
#include "common.h"

extern volatile s32 D_00401804, D_00401808, D_00401810, D_00401818, D_0040180C, D_00401894;
extern s32 D_00401830;
extern char D_003F3680[];
extern s32 *voBufGetTag(const char *, s32 *);

/* G: 8 */
s32 movVblank(s32 flag) {
    s32 frame;
    s32 *slot;

    D_00401810 = flag & 1;
    if (D_00401804 == 0) {
        return 0;
    }
    D_00401808++;
    slot = voBufGetTag(D_003F3680, &frame);
    if (slot == 0) {
        D_00401818++;
        return 0;
    }
    if (D_00401830 != 0) {
        return frame;
    }
    if (D_00401810 == 0 && *slot == 2) {
        s32 ret = frame;
        *slot = 1;
        return ret;
    }
    if (D_00401810 != 0 && *slot == 1) {
        if (D_00401830 == 0) {
            D_00401894++;
        }
        *slot = 0;
        D_0040180C = 1;
        return frame;
    }
    D_00401818 = 0;
    return 0;
}
