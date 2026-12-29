#include "common.h"
#include "field_occs.h"


void OccsSetCount(s32 count) {
    occsTable->count = count;
}

s32 func_001F2BD8(void) {
    return occsTable->count;
}
