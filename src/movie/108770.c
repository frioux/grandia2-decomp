#include "common.h"

extern void MovieShutdownDisplay(void);

void MovieDiscErrorCallback(s32 arg0, s32 arg1) {
    if (arg1 == -0x17 || arg1 == -0x21) {
        MovieShutdownDisplay();
    }
}
