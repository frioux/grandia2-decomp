#include "common.h"

extern char D_003FC198[];
extern void func_002A6A80(char *);
extern char D_003FC1C0[];
extern char D_003FC1E8[];
extern char D_003FC200[];
extern char D_003FC218[];
extern char D_003FC230[];
extern char D_003FC248[];
extern char D_003FC260[];
extern s32 D_002E718C;
extern s32 D_002E7190;

void njCnkSimpleMultiDrawShapeMotion(void) {
    func_002A6A80(D_003FC198);
}

void njCnkSimpleMultiDrawShapeMotionLink(void) {
    func_002A6A80(D_003FC1C0);
}

void njCollisionCheckBB(void) {
    func_002A6A80(D_003FC1E8);
}

void njCollisionCheckBC(void) {
    func_002A6A80(D_003FC200);
}

void njCollisionCheckBS(void) {
    func_002A6A80(D_003FC218);
}

void njCollisionCheckCC(void) {
    func_002A6A80(D_003FC230);
}

void njCollisionCheckSC(void) {
    func_002A6A80(D_003FC248);
}

void njCollisionCheckSS(void) {
    func_002A6A80(D_003FC260);
}

void func_00257D58(s32 arg0, s32 arg1) {
    if (arg0 == 0) {
        D_002E718C = arg1;
        return;
    }
    D_002E7190 = arg1;
}
