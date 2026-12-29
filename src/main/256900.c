#include "common.h"

extern void movStop();
extern u32 movPlayerStatus;

void func_00256900(void) {
}

void func_00256908(void) {
}

void movDestroy(void) {
    if (movPlayerStatus != 0xFFFFFFFF) {
        movStop();
        movPlayerStatus = 0xFFFFFFFF;
    }
}
