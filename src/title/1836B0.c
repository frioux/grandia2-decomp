#include "common.h"

extern s32 titleSndManager;

s32 func_001836B0(void) {
    return titleSndManager;
}

void func_001836C0(s32 value) {
    titleSndManager = value;
}
