#include "common.h"

extern void iopUpdate(void);
extern s32 fsDiscStatus(u8 *);
extern void iopBusyWait(void);

void func_00254E50(void) {
}

void func_00254E58(void) {
}

void func_00254E60(void) {
}

void func_00254E68(void) {
}

void func_00254E70(void) {
}

void func_00254E78(void) {
}

void func_00254E80(void) {
}

void gdFsEntryErrFunc(void) {
}

void func_00254E90(void) {
}

void func_00254E98(void) {
}

void gdFsExecServer(void) {
    iopUpdate();
}

void gdFsFinish(void) {
}

void func_00254EB0(void) {
}

s32 gdFsGetDrvStat(void) {
    u8 buf[32];
    s32 state;

    while ((state = fsDiscStatus(buf)) == 1) {
        iopBusyWait();
        iopUpdate();
    }
    switch (state) {
    case 10:
        return 1;
    case 18:
        return 4;
    case 1:
        return 6;
    case 32:
        return 9;
    case 0:
        return 2;
    default:
        return 0;
    }
}
