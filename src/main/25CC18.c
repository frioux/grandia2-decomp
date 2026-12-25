#include "common.h"

extern char D_003FCE90[];
extern void func_002A6A80(char *);
extern char D_003FCEA8[];
extern char D_003FCEC0[];
extern s32 D_002E7514;
extern char D_003FCEE0[];
extern char D_003FCEF0[];
extern char D_003FCF08[];
extern s32 D_002E717C;
extern s32 D_002E716C;

void njSetCurrentMotion(void) {
    func_002A6A80(D_003FCE90);
}

void njSetDepthQueue(void) {
    func_002A6A80(D_003FCEA8);
}

void njSetEORCallBackFunction(void) {
    func_002A6A80(D_003FCEC0);
}

void func_0025CC48(s32 value) {
    D_002E7514 = value;
}

void njSetEasyLight(void) {
    func_002A6A80(D_003FCEE0);
}

void njSetEasyLightColor(void) {
    func_002A6A80(D_003FCEF0);
}

void njSetEasyLightIntensity(void) {
    func_002A6A80(D_003FCF08);
}

void func_0025CC88(s32 value) {
    D_002E717C = value;
}

void func_0025CC98(u32 arg0) {
    D_002E716C = ((arg0 & 0xFF) << 0x10) | (arg0 & 0xFF00) | ((arg0 >> 0x10) & 0xFF);
}
