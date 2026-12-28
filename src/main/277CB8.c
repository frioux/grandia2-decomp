#include "common.h"

extern void RotateThreadReadyQueue(s32);

void switchThread(void) {
    RotateThreadReadyQueue(2);
}
