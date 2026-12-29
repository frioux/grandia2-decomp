#include "common.h"

extern char D_003FC4B0[];
extern void scePrintf(char *);
extern char D_003FC4C0[];
extern char D_003FC4D8[];

void njGetAction(void) {
    scePrintf(D_003FC4B0);
}

void njGetCameraAction(void) {
    scePrintf(D_003FC4C0);
}

void njGetCameraMotion(void) {
    scePrintf(D_003FC4D8);
}

extern s32 thMotionGetValue(s32, f32 *, s32);

void njGetCnkMotionQuaternion(f32 *out, s32 b) {
    f32 t[4];

    if (thMotionGetValue(0x2000, t, b) != 0) {
        out[0] = t[0];
        out[1] = t[1];
        out[2] = t[2];
        out[3] = t[3];
    } else {
        out[0] = 0.0f;
        out[1] = 0.0f;
        out[2] = 0.0f;
        out[3] = 0.0f;
    }
}
