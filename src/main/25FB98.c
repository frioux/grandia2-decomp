#include "common.h"

extern volatile s32 D_002E70C8;

void func_0025FB98(void) {
    D_002E70C8 = 0x1C;
}

extern void func_0025FCF8(void);
extern void func_00260B58(void);
extern void func_0025F7E8(void);
extern void func_00260A80(void);
extern void func_00260C10(void);
extern s32 func_002608F8(void);
extern void func_00260A40(void);
extern void DisableIntc(s32);
extern s32 EnableIntc(s32);
extern void WakeupThread(s32);
extern void printf(const char *, ...);
extern volatile s32 D_0040FF64;
extern s32 D_002E70C0;
extern s32 D_002E70D4;
extern s32 D_00420170;
extern char D_003FD5E0[];

void func_0025FBB0(void) {
    s32 i;
    D_0040FF64 = 0;
    func_0025FCF8();
    func_00260B58();
    DisableIntc(2);
    func_0025F7E8();
    func_00260A80();
    func_00260C10();
    EnableIntc(2);
    D_002E70C0 = *((volatile s32 *) 0x10000000);
    while (D_0040FF64 == 0) {
        for (i = 0; i < 10; i++) {
            if (D_0040FF64 != 0) {
                break;
            }
        }
    }
    WakeupThread(D_00420170);
    D_0040FF64 = 0;
    DisableIntc(2);
    if (func_002608F8() == (-1)) {
        printf(D_003FD5E0);
        while (1) {
        }
    }
    func_00260A40();
    EnableIntc(2);
    *((volatile s32 *) 0x10000000) = 0;
    D_002E70D4++;
}
