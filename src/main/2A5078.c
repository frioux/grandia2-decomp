#include "common.h"

extern s32 *__errno();

s32 func_002A5078(void) {
    *__errno() = 5;
    return -1;
}
