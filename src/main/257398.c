#include "common.h"

extern s32 cnkMorphVertices;

s32 func_00257398(s32 unused, s32 value) {
    if (value != 0) {
        cnkMorphVertices = value;
    }
    return 0;
}
