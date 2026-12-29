#include "common.h"

extern char D_003FC5E0[];
extern void scePrintf(char *);
extern char D_003FC5F8[];
extern s32 D_002E8470;
extern s32 njVertexBuffer;
extern s32 njVertexBufferSize;

void njGetTranslation(void) {
    scePrintf(D_003FC5E0);
}

void njHermiteSpline(void) {
    scePrintf(D_003FC5F8);
}

void func_002594B0(s32 value) {
    D_002E8470 = value;
}

void njInit3D(s32 arg0, s32 arg1) {
    njVertexBuffer = arg0;
    njVertexBufferSize = arg1;
}
