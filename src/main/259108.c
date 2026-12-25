#include "common.h"

extern char D_003FC4B0[];
extern void func_002A6A80(char *);
extern char D_003FC4C0[];
extern char D_003FC4D8[];

void njGetAction(void) {
    func_002A6A80(D_003FC4B0);
}

void njGetCameraAction(void) {
    func_002A6A80(D_003FC4C0);
}

void njGetCameraMotion(void) {
    func_002A6A80(D_003FC4D8);
}

extern s32 func_00268EE8(s32, f32 *, s32);

void func_00259138(f32 *out, s32 b) {
    f32 t[4];

    if (func_00268EE8(0x2000, t, b) != 0) {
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
