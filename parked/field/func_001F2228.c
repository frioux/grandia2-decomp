/* score 660. */
#include "common.h"

void OccWrapAngles3(s32 *angle) {
    s32 i;
    s32 *p;
    for (i = 0; i < 3; i++) {
        p = &angle[i];
        if ((*p) > 0) {
            while ((*p) > 0x8000) {
                do {
                }
                while (0);
                do {
                    *p -= 0x10000;
                }
                while (0);
            }
        } else {
            while ((*p) < (-0x8000)) {
                *p += 0x10000;
            }
        }
    }
}
