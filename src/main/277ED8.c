#include "common.h"

extern void switchThread();

void defMain(void) {
loop_1:
    switchThread();
    goto loop_1;
}
