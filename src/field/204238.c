#include "common.h"

extern s32 *mapEntrances;

void MapEntranceClearCount(void) {
    *mapEntrances = 0;
}
