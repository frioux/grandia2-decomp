/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

double atof(const char *);
s32 strtod(s32, s32);
double atof(const char *arg0) {
    return ((double (*)(const char *, char **))strtod)(arg0, 0);
}
