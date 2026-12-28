#include "common.h"

extern s32 D_002AF3A0;

void func_002515F8(s32 value) {
    D_002AF3A0 = value;
}

extern void func_00250720(void);
extern void func_00251760(void);
extern void func_00251808(void);
extern s32 func_002518A0(void);
extern void func_00251918(void);
extern void func_002519F8(void);
extern void func_00251C40(void *, s32, s32);
extern s32 func_00254EB8(void);
extern void func_00255678(void);
extern void func_0025DBA0(void);
extern void func_0025EE20(void);
extern s32 D_002E6190;
extern char D_003FAA68[], D_003FAA90[], D_003FAAB8[], D_003FAAD8[];

s32 func_00251608(s32 mode) {
    s32 choice;

    D_002E6190 = mode;
    func_00251760();
    func_00251918();
    if (mode == 0) {
        func_00251C40(D_003FAA68, 0x80, 0x80);
        func_00251C40(D_003FAA90, 0x80, 0xA0);
        func_00251C40(D_003FAAB8, 0x80, 0xE0);
    } else {
        func_00251C40(D_003FAAD8, 0x80, 0x80);
        func_00251C40(D_003FAAB8, 0x80, 0xE0);
    }
    while (1) {
        choice = func_002518A0();
        func_0025DBA0();
        func_00250720();
        if (choice == -1) {
            break;
        }
        if (choice == -2) {
            break;
        }
        choice = func_00254EB8();
        if (choice == 6 || choice == 0) {
            func_00255678();
        }
        if (choice == 6) {
            choice = -2;
            break;
        }
        choice = -2;
    }
    func_002519F8();
    if (choice == -1) {
        choice = 0;
    }
    func_00251808();
    if (D_002E6190 == 1) {
        func_0025EE20();
    }
    return choice;
}
