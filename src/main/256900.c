#include "common.h"

extern void movStop();
extern u32 movCurrentMovie;

void func_00256900(void) {
}

void func_00256908(void) {
}

void func_00256910(void) {
    if (movCurrentMovie != 0xFFFFFFFF) {
        movStop();
        movCurrentMovie = 0xFFFFFFFF;
    }
}
