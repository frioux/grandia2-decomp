/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern void dptofp(s32);
extern s32 strtod();

void strtof(void) {
    dptofp(strtod());
    NO_TAIL_CALL();
}
