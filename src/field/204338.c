#include "common.h"
#include "slots.h"

void McSyncWait(void) {
    do {

    } while (mcCheckSync() != 0);
}
