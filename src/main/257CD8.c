#include "common.h"

extern char D_003FC198[];
extern void scePrintf(char *);
extern char D_003FC1C0[];
extern char D_003FC1E8[];
extern char D_003FC200[];
extern char D_003FC218[];
extern char D_003FC230[];
extern char D_003FC248[];
extern char D_003FC260[];
extern s32 njBlendSrcMode;
extern s32 njBlendDstMode;

void njCnkSimpleMultiDrawShapeMotion(void) {
    scePrintf(D_003FC198);
}

void njCnkSimpleMultiDrawShapeMotionLink(void) {
    scePrintf(D_003FC1C0);
}

void njCollisionCheckBB(void) {
    scePrintf(D_003FC1E8);
}

void njCollisionCheckBC(void) {
    scePrintf(D_003FC200);
}

void njCollisionCheckBS(void) {
    scePrintf(D_003FC218);
}

void njCollisionCheckCC(void) {
    scePrintf(D_003FC230);
}

void njCollisionCheckSC(void) {
    scePrintf(D_003FC248);
}

void njCollisionCheckSS(void) {
    scePrintf(D_003FC260);
}

void njColorBlendingMode(s32 arg0, s32 arg1) {
    if (arg0 == 0) {
        njBlendSrcMode = arg1;
        return;
    }
    njBlendDstMode = arg1;
}
