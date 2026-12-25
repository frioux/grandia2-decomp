#include "common.h"

extern char D_003FCF28[];
extern void func_002A6A80(char *);
extern char D_003FCF38[];
extern char D_003FCF50[];
extern char D_003FCF68[];
extern char D_003FCF80[];
extern char D_003FCF98[];
extern char D_003FCFB0[];
extern char D_003FCFC8[];
extern void func_002694B8(s32);
extern s32 D_002E6BA0;

void njSetLight(void) {
    func_002A6A80(D_003FCF28);
}

void njSetLightAlpha(void) {
    func_002A6A80(D_003FCF38);
}

void njSetLightAngle(void) {
    func_002A6A80(D_003FCF50);
}

void njSetLightColor(void) {
    func_002A6A80(D_003FCF68);
}

void njSetLightDirection(void) {
    func_002A6A80(D_003FCF80);
}

void njSetLightIntensity(void) {
    func_002A6A80(D_003FCF98);
}

void njSetLightLocation(void) {
    func_002A6A80(D_003FCFB0);
}

void njSetLightRange(void) {
    func_002A6A80(D_003FCFC8);
}

void func_0025CF28(s32 arg0) {
    s32 var_a0;

    var_a0 = arg0;
    if (var_a0 == 0) {
        var_a0 = D_002E6BA0;
    }
    func_002694B8(var_a0);
}
