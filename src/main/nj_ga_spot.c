/* Ninja GA: spot lights and the rest of the GA calls. */
#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} V3;

typedef struct {
    s16 state;
    s16 kind;
    u16 buttons;
    s8 rx;
    s8 ry;
    s8 lx;
    s8 ly;
    u8 press[12];
    u8 unk16[0x2];
    s32 connected;
    u8 unk1C[0x4];
} P;

typedef struct {
    u8 unk0[0x8];
    u32 held;
    u32 up;
    u32 pressed;
    u32 released;
    u16 lowRumble;
    u16 highRumble;
    s16 f1C;
    s16 f1E;
    s16 f20;
    s16 f22;
    u8 unk24[0x8];
    u32 previous;
    u8 unk30[0x4];
} State;

extern V3 njCnkGaMultiLightPoint[];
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
extern char D_003FD228[];
extern void scePrintf(char *);
extern char D_003FD248[];
extern char D_003FD268[];
extern char D_003FD288[];
extern char D_003FD2A8[];
extern char D_003FD2D0[];
extern char D_003FD2F0[];
extern char D_003FD310[];
extern char D_003FD340[];
s32 scePadGetState(s32, s32);
s32 scePadInfoMode(s32, s32, s32, s32);
s32 scePadSetMainMode(s32, s32, s32, s32);
s32 scePadInfoPressMode(s32, s32);
s32 scePadInfoAct(s32, s32, s32, s32);
s32 scePadSetActAlign(s32, s32, u8 *);
s32 scePadEnterPressMode(s32, s32);
s32 scePadGetReqState(s32, s32);

void njCnkSetGaMultiLightPoint(s32 index, f32 x, f32 y, f32 z) {
    njCnkGaMultiLightPoint[index - 2].x = x;
    njCnkGaMultiLightPoint[index - 2].y = y;
    njCnkGaMultiLightPoint[index - 2].z = z;
}

void njCnkSetGaMultiLightRange(s32 index, f32 a, f32 b) {
    njCnkGaMultiLightRangeNear[index - 2] = a;
    njCnkGaMultiLightRangeFar[index - 2] = b;
}

void njCnkSetGaMultiLightSpecular(s32 i, s32 value) {
    s32 j;

    if (i == 0) {
        for (j = 3; j >= 0; j--) {
            njCnkGaMultiLightSpecular[j] = value;
        }
    } else {
        njCnkGaMultiLightSpecular[i - 1] = value;
    }
}

void njCnkSetGaMultiLightSpecularIntensity(s32 index, f32 value) {
    njCnkGaMultiLightSpecularIntensity[index - 1] = value;
}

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

void njCnkSetGaMultiLightSwitch(s32 i, s32 value) {
    s32 j;

    if (i == 0) {
        for (j = 3; j >= 0; j--) {
            njCnkGaMultiLightSwitch[j] = value;
        }
    } else {
        njCnkGaMultiLightSwitch[i - 1] = value;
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

void njCnkSetGaMultiSpotLightSwitch(s32 index, s32 value) {
    njCnkGaMultiSpotLightSwitchTable[index] = value;
}

void njCnkSetGaMultiSpotLight(void) {
    scePrintf(D_003FD228);
}

void njCnkSetGaMultiSpotLightAlpha(void) {
    scePrintf(D_003FD248);
}

void njCnkSetGaMultiSpotLightAngle(void) {
    scePrintf(D_003FD268);
}

void njCnkSetGaMultiSpotLightColor(void) {
    scePrintf(D_003FD288);
}

void njCnkSetGaMultiSpotLightMatrices(void) {
    scePrintf(D_003FD2A8);
}

void njCnkSetGaMultiSpotLightPoint(void) {
    scePrintf(D_003FD2D0);
}

void njCnkSetGaMultiSpotLightRange(void) {
    scePrintf(D_003FD2F0);
}

void njCnkSetGaMultiSpotLightSpecularIntensity(void) {
    scePrintf(D_003FD310);
}

void njCnkSetGaMultiSpotLightVector(void) {
    scePrintf(D_003FD340);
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
