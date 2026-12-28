#include "common.h"

/* score 1110. The plain loops over angle[i], which the disc's reloads ask for,
 * are too short for the assembler as they come out here. */

/* Brings three angles back into half a turn either way. */
void func_001F2228(s32 *angle) {
    s32 i;
    s32 *p;

    for (i = 0; i < 3; i++) {
        p = &angle[i];
        if (*p > 0) {
            while (*p > 0x8000) {
                *p -= 0x10000;
            }
        } else {
            while (*p < -0x8000) {
                *p += 0x10000;
            }
        }
    }
}
