/* Third-party library code (libgcc, GPL with the GCC runtime library exception): see THIRD_PARTY.md. */
#include "common.h"

s64 __fixdfdi(double);
s64 __fixunsdfdi(double);
s64 __fixdfdi(double a) {
    if (a < 0)
        return -__fixunsdfdi(-a);
    return __fixunsdfdi(a);
}
