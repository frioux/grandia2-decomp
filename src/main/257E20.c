#include "common.h"

extern char D_003FC2A8[];
extern void scePrintf(char *);
extern char D_003FC2B8[];
extern char D_003FC2C0[];
extern char D_003FC2D0[];
extern char D_003FC2E8[];
extern char D_003FC300[];

void njCosec(void) {
    scePrintf(D_003FC2A8);
}

void njCot(void) {
    scePrintf(D_003FC2B8);
}

void njCreateLight(void) {
    scePrintf(D_003FC2C0);
}

void njCubicBezierSpline(void) {
    scePrintf(D_003FC2D0);
}

void njDeleteAllLight(void) {
    scePrintf(D_003FC2E8);
}

void njDeleteLight(void) {
    scePrintf(D_003FC300);
}
