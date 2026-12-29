#include "common.h"

void thStripNodeClear(s32 *self) {
    self[12] = 0;
    self[6] = 0;
    self[11] = 0;
    self[9] = -1;
}
