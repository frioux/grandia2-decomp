#include "common.h"

extern char D_003FCDD8[];
extern void scePrintf(char *);
extern void njRotateX(s32, s32);
extern void njRotateXYZ(s32, s32, s32, s32);
extern void njRotateY(s32, s32);
extern void njRotateZ(s32, s32);

void njRotateCameraPositionZ(void) {
    scePrintf(D_003FCDD8);
}

void njRotateEx(void *arg0, s32 arg1) {
    if (arg1 == 1) {
        njRotateY(0, *(s32 *)((u8 *)(arg0) + 4));
        njRotateX(0, *(s32 *)((u8 *)(arg0) + 0));
        njRotateZ(0, *(s32 *)((u8 *)(arg0) + 8));
        return;
    }
    njRotateXYZ(0, *(s32 *)((u8 *)(arg0) + 0), *(s32 *)((u8 *)(arg0) + 4), *(s32 *)((u8 *)(arg0) + 8));
}
