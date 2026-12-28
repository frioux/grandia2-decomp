#include "common.h"

extern char D_003FCF28[];
extern void scePrintf(char *);
extern char D_003FCF38[];
extern char D_003FCF50[];
extern char D_003FCF68[];
extern char D_003FCF80[];
extern char D_003FCF98[];
extern char D_003FCFB0[];
extern char D_003FCFC8[];
extern void func_002694B8(s32);
extern s32 njCurrentMatrix;

void njSetLight(void) {
    scePrintf(D_003FCF28);
}

void njSetLightAlpha(void) {
    scePrintf(D_003FCF38);
}

void njSetLightAngle(void) {
    scePrintf(D_003FCF50);
}

void njSetLightColor(void) {
    scePrintf(D_003FCF68);
}

void njSetLightDirection(void) {
    scePrintf(D_003FCF80);
}

void njSetLightIntensity(void) {
    scePrintf(D_003FCF98);
}

void njSetLightLocation(void) {
    scePrintf(D_003FCFB0);
}

void njSetLightRange(void) {
    scePrintf(D_003FCFC8);
}

void njSetMatrix(s32 arg0) {
    s32 var_a0;

    var_a0 = arg0;
    if (var_a0 == 0) {
        var_a0 = njCurrentMatrix;
    }
    func_002694B8(var_a0);
}
