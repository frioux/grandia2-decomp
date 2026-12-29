#include "common.h"

void LightGetPositionXYZTenant(void *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    *arg1 = *(f32 *)((u8 *)(arg0) + 4);
    *arg2 = *(f32 *)((u8 *)(arg0) + 8);
    *arg3 = *(f32 *)((u8 *)(arg0) + 0xC);
}

void LightOnTenant(void *arg0) {
    *(u8 *)((u8 *)(arg0) + 3) = (u8) (*(u8 *)((u8 *)(arg0) + 3) | 1);
}

void LightOffTenant(void *arg0) {
    *(u8 *)((u8 *)(arg0) + 3) = (u8) (*(u8 *)((u8 *)(arg0) + 3) & 0xFE);
}
