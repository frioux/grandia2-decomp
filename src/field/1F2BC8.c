#include "common.h"

extern s32 *occsTable;

void OccsSetCount(s32 arg0) {
    *occsTable = arg0;
}

s32 func_001F2BD8(void) {
    return *occsTable;
}
