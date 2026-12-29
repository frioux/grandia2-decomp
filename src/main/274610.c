#include "common.h"

extern void gsMemFreeAll();
extern void thTexBufferInit();
extern void thTexMan_Init();
extern void thTexStateReset();
extern void thTexBufferFreeAll();

void thTexReleaseAll(void) {
    gsMemFreeAll();
    thTexBufferFreeAll();
    thTexBufferInit();
    thTexMan_Init();
    thTexStateReset();
}
