#include "common.h"
#include "field_occs.h"


void OccsSetCount(s32 count) {
    occsTable->count = count;
}

s32 OccsGetCount(void) {
    return occsTable->count;
}
