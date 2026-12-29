/* Third-party library code (newlib): see THIRD_PARTY.md. */
#include "common.h"

extern s8 ctypeTable;

s32 isalpha(s32 arg0) {
    return (*(arg0 + (&ctypeTable))) & 3;
}
