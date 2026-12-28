#include "common.h"

extern s32 fflush();

s32 lflush(void) {
    return fflush();
}
