#include "common.h"

extern char D_003FBDB0[];
extern void scePrintf(char *);
extern s32 njDisplayOffsetX;
extern s32 njDisplayOffsetY;

void njAddMatrix(void) {
    scePrintf(D_003FBDB0);
}

void njAddVector(void *arg0, void *arg1) {
    *(f32 *)((u8 *)(arg0) + 0) = (f32) (*(f32 *)((u8 *)(arg0) + 0) + *(f32 *)((u8 *)(arg1) + 0));
    *(f32 *)((u8 *)(arg0) + 4) = (f32) (*(f32 *)((u8 *)(arg0) + 4) + *(f32 *)((u8 *)(arg1) + 4));
    *(f32 *)((u8 *)(arg0) + 8) = (f32) (*(f32 *)((u8 *)(arg0) + 8) + *(f32 *)((u8 *)(arg1) + 8));
}

void njAdjustDisplay(s32 arg0, s32 arg1) {
    njDisplayOffsetX = arg0;
    njDisplayOffsetY = arg1;
}
