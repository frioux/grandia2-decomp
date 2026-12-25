#include "common.h"

extern void func_00250D98();
extern void func_0025EE20();
extern s32 D_002AF390;
extern char D_003FA8C0[];
extern char D_003FA8D0[];
extern void func_00298678(void);
extern void func_0025F668(void);
extern void func_00250460(void);
extern void func_002500C8(void);
extern void func_00250DE0(void);
extern void func_00250678(void);
extern void func_00250920(void);
extern u32 LoadProgram(s32, s32);
extern void func_0025AE08(s32, char *);
extern void func_00250598(void);
extern int printf(const char *, ...);

void func_00250598(void) {
    func_00250D98();
    func_0025EE20();
}

void func_002505B8(void) {
    u32 arg = 0;

    func_00298678();
    func_0025F668();
    printf(D_003FA8C0);
    func_00250460();
    func_002500C8();
    func_00250DE0();
    func_00250678();
    func_00250920();
    while (D_002AF390 < 0x10) {
        arg = LoadProgram(D_002AF390, arg);
        D_002AF390 = arg & 0xFFFF;
        arg >>= 16;
        if (arg == 0xFFFF) {
            func_0025AE08(0x20002, D_003FA8D0);
            break;
        }
    }
    func_00250598();
}
