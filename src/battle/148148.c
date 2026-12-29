#include "common.h"
#include "battle.h"

extern s32 *btlResult;

void ResultClearPending(void) {
    btlResult[2] = 0;
}
