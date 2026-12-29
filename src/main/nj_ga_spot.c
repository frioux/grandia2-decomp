/* Ninja GA: spot lights and the rest of the GA calls. */
#include "ninja.h"

extern NJS_POINT3 njCnkGaMultiLightPoint[];
extern f32 njCnkGaMultiLightRangeNear[];
extern f32 njCnkGaMultiLightRangeFar[];
extern s32 njCnkGaMultiLightSpecular[];
extern f32 njCnkGaMultiLightSpecularIntensity[];
extern f32 SpecOffset[3];
extern f32 SpecThreshold[3];
extern s32 njCnkGaMultiLightSwitch[];
extern f32 njCnkGaMultiLightVector[3];
extern s32 D_002E75A4;
extern s32 njCnkGaMultiSpotLightSwitchTable[];
extern void scePrintf(const char *format, ...);

void njCnkSetGaMultiLightPoint(s32 n, f32 x, f32 y, f32 z) {
    njCnkGaMultiLightPoint[n - 2].x = x;
    njCnkGaMultiLightPoint[n - 2].y = y;
    njCnkGaMultiLightPoint[n - 2].z = z;
}

void njCnkSetGaMultiLightRange(s32 n, f32 nrange, f32 frange) {
    njCnkGaMultiLightRangeNear[n - 2] = nrange;
    njCnkGaMultiLightRangeFar[n - 2] = frange;
}

void njCnkSetGaMultiLightSpecular(s32 n, s32 flag) {
    s32 i;

    if (n == 0) {
        for (i = 3; i >= 0; i--) {
            njCnkGaMultiLightSpecular[i] = flag;
        }
    } else {
        njCnkGaMultiLightSpecular[n - 1] = flag;
    }
}

void njCnkSetGaMultiLightSpecularIntensity(s32 n, f32 intensity) {
    njCnkGaMultiLightSpecularIntensity[n - 1] = intensity;
}

/* these two keep their three values the other way round */
void SpecSetOffset(f32 x, f32 y, f32 z) {
    SpecOffset[0] = z;
    SpecOffset[1] = y;
    SpecOffset[2] = x;
}

void SpecSetThreshold(f32 x, f32 y, f32 z) {
    SpecThreshold[0] = z;
    SpecThreshold[1] = y;
    SpecThreshold[2] = x;
}

void njCnkSetGaMultiLightSwitch(s32 n, s32 flag) {
    s32 i;

    if (n == 0) {
        for (i = 3; i >= 0; i--) {
            njCnkGaMultiLightSwitch[i] = flag;
        }
    } else {
        njCnkGaMultiLightSwitch[n - 1] = flag;
    }
}

void njCnkSetGaMultiLightVector(f32 x, f32 y, f32 z) {
    njCnkGaMultiLightVector[0] = x;
    njCnkGaMultiLightVector[1] = y;
    njCnkGaMultiLightVector[2] = z;
}

void func_0025E0B8(s32 value) {
    D_002E75A4 = value;
}

void njCnkSetGaMultiSpotLightSwitch(s32 n, s32 flag) {
    njCnkGaMultiSpotLightSwitchTable[n] = flag;
}

void njCnkSetGaMultiSpotLight(void) {
    scePrintf(STR_003FD228);
}

void njCnkSetGaMultiSpotLightAlpha(void) {
    scePrintf(STR_003FD248);
}

void njCnkSetGaMultiSpotLightAngle(void) {
    scePrintf(STR_003FD268);
}

void njCnkSetGaMultiSpotLightColor(void) {
    scePrintf(STR_003FD288);
}

void njCnkSetGaMultiSpotLightMatrices(void) {
    scePrintf(STR_003FD2A8);
}

void njCnkSetGaMultiSpotLightPoint(void) {
    scePrintf(STR_003FD2D0);
}

void njCnkSetGaMultiSpotLightRange(void) {
    scePrintf(STR_003FD2F0);
}

void njCnkSetGaMultiSpotLightSpecularIntensity(void) {
    scePrintf(STR_003FD310);
}

void njCnkSetGaMultiSpotLightVector(void) {
    scePrintf(STR_003FD340);
}

void func_0025E170(void) {
}

void func_0025E178(void) {
}

void func_0025E180(void) {
}

void func_0025E188(void) {
}

void func_0025E190(void) {
}

void func_0025E198(void) {
}

void func_0025E1A0(void) {
}

void func_0025E1A8(void) {
}

void func_0025E1B0(void) {
}

void func_0025E1B8(void) {
}

void func_0025E1C0(void) {
}

void func_0025E1C8(void) {
}

void func_0025E1D0(void) {
}

void func_0025E1D8(void) {
}

void func_0025E1E0(void) {
}

void func_0025E1E8(void) {
}

void func_0025E1F0(void) {
}

void func_0025E1F8(void) {
}

void func_0025E200(void) {
}

void func_0025E208(void) {
}

void func_0025E210(void) {
}

void func_0025E218(void) {
}

void func_0025E220(void) {
}

void func_0025E228(void) {
}

void func_0025E230(void) {
}

void func_0025E238(void) {
}

void func_0025E240(void) {
}

void func_0025E248(void) {
}

void func_0025E250(void) {
}

void func_0025E258(void) {
}

void func_0025E260(void) {
}

void func_0025E268(void) {
}

void func_0025E270(void) {
}

void func_0025E278(void) {
}

void func_0025E280(void) {
}

void func_0025E288(void) {
}

void func_0025E290(void) {
}

void func_0025E298(void) {
}

void func_0025E2A0(void) {
}

void func_0025E2A8(void) {
}

void func_0025E2B0(void) {
}

void func_0025E2B8(void) {
}

void func_0025E2C0(void) {
}

void func_0025E2C8(void) {
}

void func_0025E2D0(void) {
}

void func_0025E2D8(void) {
}

void func_0025E2E0(void) {
}

void func_0025E2E8(void) {
}

void func_0025E2F0(void) {
}

void func_0025E2F8(void) {
}

void func_0025E300(void) {
}

void func_0025E308(void) {
}

void func_0025E310(void) {
}

void func_0025E318(void) {
}

void func_0025E320(void) {
}

void func_0025E328(void) {
}

void func_0025E330(void) {
}

void func_0025E338(void) {
}

void func_0025E340(void) {
}
