#include "common.h"

extern void func_00192B20();
extern void func_00193650();
extern void func_00193A48();
extern void func_00196F70();
extern void func_00191CC8();
extern void func_00194118();
extern s32 func_00208B40(s32);
extern s32 D_00236E20;

void func_00191D40(void) {
    func_00196F70();
    func_00193A48();
    func_00192B20();
    func_00193650();
}

void func_00191D70(void) {
    func_00194118();
    func_00191CC8();
}

void func_00191D90(void) {
    if (D_00236E20 == 0) {
        D_00236E20 = func_00208B40(0x400);
    }
}
