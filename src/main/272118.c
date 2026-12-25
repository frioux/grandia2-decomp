#include "common.h"

extern u32 D_00DBCE54;

void func_00272118(void) {
    D_00DBCE54 = 0xFFFFFFFF;
}

extern s32 D_003E98A0[];
extern u32 D_00DBCE58;
extern char D_003FE338[];
extern s32 func_00270A58(s32, s32, s32);
extern void func_00271F28(void);
extern void func_002720D8(void);
extern void func_002A6A80(char *, ...);

void func_00272130(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_003E98A0[i] = func_00270A58(0x10, 0x10, 0);
    }
    func_00271F28();
    D_00DBCE58 = func_00270A58(0x200, 0x200, 0);
    if (D_00DBCE58 == 0xFFFFFFFD) {
        func_002A6A80(D_003FE338, 0xFFFFFFFD, 0xFFFFFFFD);
        for (;;) {
        }
    }
    func_002720D8();
}
