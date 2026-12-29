#include "common.h"

extern char D_003FCE90[];
extern void scePrintf(char *);
extern char D_003FCEA8[];
extern char D_003FCEC0[];
extern s32 thDrawFrameCallback;
extern char D_003FCEE0[];
extern char D_003FCEF0[];
extern char D_003FCF08[];
extern s32 thFadeColor;
extern s32 njFogColor;

void njSetCurrentMotion(void) {
    scePrintf(D_003FCE90);
}

void njSetDepthQueue(void) {
    scePrintf(D_003FCEA8);
}

void njSetEORCallBackFunction(void) {
    scePrintf(D_003FCEC0);
}

void thSetDrawFrameCallback(s32 value) {
    thDrawFrameCallback = value;
}

void njSetEasyLight(void) {
    scePrintf(D_003FCEE0);
}

void njSetEasyLightColor(void) {
    scePrintf(D_003FCEF0);
}

void njSetEasyLightIntensity(void) {
    scePrintf(D_003FCF08);
}

void thSetFadeColor(s32 value) {
    thFadeColor = value;
}

void njSetFogColor(u32 arg0) {
    njFogColor = ((arg0 & 0xFF) << 0x10) | (arg0 & 0xFF00) | ((arg0 >> 0x10) & 0xFF);
}
