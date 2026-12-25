#include "common.h"

extern void func_00254EA8();
extern void func_0025EAB8();
extern void func_0025F078();
extern void func_0025F288();
extern void func_0025F458();
extern void func_0025F620(s32);
extern void njExitSystem();

void func_00250D98(void) {
    func_00254EA8();
    func_0025F458();
    func_0025EAB8();
    njExitSystem();
    func_0025F288();
    func_0025F078();
    func_0025F620(0xF);
}
