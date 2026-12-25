#include "common.h"

extern void (**D_0010C4EC)(void);

void func_001097D8(void) {
}

void func_001097E0(void) {
    while (*D_0010C4EC != 0) {
        ++D_0010C4EC;
        (*(D_0010C4EC - 1))();
    }
}
