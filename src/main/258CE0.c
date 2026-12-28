#include "common.h"

extern void func_00267A70(s32, s32, s32, s32);
extern s32 func_002745D8(s32);
extern s32 D_002E6D28;
extern s32 D_002E74F8;
extern void func_00267A20(s32, s32, s32, s32);

void njDrawTexture3D(s32 arg0, s32 arg1, s32 arg2) {
    func_00267A70(func_002745D8(D_002E6D28), arg1, arg0, arg2);
}

void njDrawTexture3DExEnd(void) {
    D_002E74F8 &= 0xFFFFFFFB;
}

void njDrawTexture3DExSetData(s32 arg0, s32 arg1) {
    func_00267A70(func_002745D8(D_002E6D28), arg1, arg0, ((s32) D_002E74F8 >> 3) & 1);
}

void njDrawTexture3DExStart(s32 arg0) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v0 = D_002E74F8;
    temp_v1 = temp_v0 | 4;
    D_002E74F8 = temp_v1;
    if (arg0 != 0) {
        D_002E74F8 = temp_v0 | 0xC;
        return;
    }
    D_002E74F8 = temp_v1 & 0xFFFFFFF7;
}

void func_00258DE8(s32 arg0, s32 arg1, s32 arg2) {
    func_00267A20(func_002745D8(D_002E6D28), arg1, arg0, arg2);
}

void func_00258E40(void) {
    D_002E74F8 &= 0xFFFFFFBF;
}
