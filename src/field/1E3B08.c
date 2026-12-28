#include "common.h"

extern s32 *occTable;

s32 OccGetCount(void) {
    return *occTable;
}
