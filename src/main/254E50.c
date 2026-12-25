#include "common.h"

extern void func_00274E10(void);
extern s32 func_002755F8(u8 *);
extern void func_00279E00(void);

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

void func_00254E88(void) {
}

void func_00254E90(void) {
}

void func_00254E98(void) {
}

void func_00254EA0(void) {
    func_00274E10();
}

void func_00254EA8(void) {
}

void func_00254EB0(void) {
}

s32 func_00254EB8(void) {
    u8 buf[32];
    s32 state;

    while ((state = func_002755F8(buf)) == 1) {
        func_00279E00();
        func_00274E10();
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
