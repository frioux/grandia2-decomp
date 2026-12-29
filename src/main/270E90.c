#include "common.h"

extern s32 gsMemFreeUnits;

s32 gsMemGetFree(void) {
    return gsMemFreeUnits;
}
