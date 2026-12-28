/* score 720 with the globals volatile, as the interrupt handlers that share them would have them. */
#include "common.h"

extern volatile s32 D_00401804, D_00401808, D_00401810, D_00401818, D_00401830, D_0040180C, D_00401894;
extern char D_003F3680[];
extern s32 *voBufGetTag(const char *, s32 *);

/* G: 8 */
s32 movVblank(s32 flag) {
    s32 frame;
    s32 *slot;

    D_00401810 = flag & 1;
    if (D_00401804 != 0) {
        D_00401808++;
        slot = voBufGetTag(D_003F3680, &frame);
        if (slot == 0) {
            D_00401818++;
            return 0;
        }
        if (D_00401830 == 0) {
            if (D_00401810 == 0 && *slot == 2) {
                *slot = 1;
                return frame;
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
        return 0;
    }
    return 0;
}

