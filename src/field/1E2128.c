#include "common.h"

void EvtAreaEnable(void *arg0) {
    *(u8 *)((u8 *)(arg0) + 7) = (u8) (*(u8 *)((u8 *)(arg0) + 7) | 1);
}

void EvtAreaDisable(void *arg0) {
    *(u8 *)((u8 *)(arg0) + 7) = (u8) (*(u8 *)((u8 *)(arg0) + 7) & 0xFE);
}

s32 EvtAreaIsEnabled(void *arg0) {
    return *(u8 *)((u8 *)(arg0) + 7) & 1;
}
