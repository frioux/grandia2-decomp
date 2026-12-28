#include "common.h"

void LogoRelease(void) {
    (*(void (**)(void))0x10065C)();
    (*(void (**)(void))0x100660)();
}
