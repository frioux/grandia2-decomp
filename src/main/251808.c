#include "common.h"

extern void func_00258FD0();
extern void func_0025B6A8();
extern void njStopDisplay();
extern void func_0025AE08(s32, s32 *);
extern void func_0029C0D0(s32 *, s32 *, s32, s32);
extern s32 D_002AF4E8;
extern s32 D_002AF4EC;
extern s32 D_002E6190;
extern s32 D_002E6198;
extern s32 D_003FAAF8;

void func_00251808(void) {
    func_00258FD0();
    njStopDisplay();
    func_0025B6A8();
}

void func_00251830(void) {
    if (D_002E6190 == 1) {
        func_0029C0D0(&D_002E6198, &D_003FAAF8, D_002AF4E8, D_002AF4EC);
        func_0025AE08(0x14000F, &D_002E6198);
    }
}
