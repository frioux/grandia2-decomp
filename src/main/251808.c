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

typedef struct {
    s32 unk0[2];
    u32 held;
    s32 unkC;
    u32 trigger;
} P;
extern P *func_002510F8(s32);
extern void func_00251830(void);
extern void func_0025D238(u8 *);
extern u8 D_002E4F40[];
extern u8 D_002E5030[];
extern void func_00258C70(u8 *, s32, s32, s32);

s32 func_002518A0(void) {
    P *p = func_002510F8(1);

    if ((p->held & 0x60E) == 0x60E) {
        return -2;
    }
    if (!(p->trigger & 8)) {
        func_00251830();
        func_0025D238(D_002E4F40);
        func_00258C70(D_002E5030, 4, 0, 0);
        return 0;
    }
    return -1;
}
