#include "common.h"

extern void IpPanelUpdate();
extern void njReleaseTextureAll();
extern void njStopDisplay();
extern void njPrintC(s32, s32 *);
extern void sprintf(s32 *, s32 *, s32, s32);
extern s32 D_002AF4E8;
extern s32 D_002AF4EC;
extern s32 D_002E6190;
extern s32 D_002E6198;
extern s32 D_003FAAF8;

void BtlHudUpdate(void) {
    IpPanelUpdate();
    njStopDisplay();
    njReleaseTextureAll();
}

void func_00251830(void) {
    if (D_002E6190 == 1) {
        sprintf(&D_002E6198, &D_003FAAF8, D_002AF4E8, D_002AF4EC);
        njPrintC(0x14000F, &D_002E6198);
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
extern void njSetTexture(u8 *);
extern u8 D_002E4F40[];
extern u8 D_002E5030[];
extern void njDrawTexture(u8 *, s32, s32, s32);

s32 func_002518A0(void) {
    P *p = func_002510F8(1);

    if ((p->held & 0x60E) == 0x60E) {
        return -2;
    }
    if (!(p->trigger & 8)) {
        func_00251830();
        njSetTexture(D_002E4F40);
        njDrawTexture(D_002E5030, 4, 0, 0);
        return 0;
    }
    return -1;
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} W;
extern W D_002E4F48;
extern W *D_002E4F54;
extern void *D_002E4FD0;
extern u8 D_002E4FD8[], D_002E4F58[], D_002E4F40[];
extern s32 func_0025EE50(s32);
extern void *func_0025F090(s32);
extern void njSetTextureInfo(u8 *, void *, s32, s32, s32);
extern void njSetTextureName(u8 *, u8 *, s32, s32);
extern void njLoadTexture(u8 *);
extern void njSetTexture(u8 *);
extern void func_00251AA0(void *, u32, s32);
extern void func_0025B510(s32, void *, s32, s32);
extern void func_00251A08(s32, s32);

void func_00251918(void) {
    D_002E4F54 = &D_002E4F48;
    D_002E4F54->unk0 = func_0025EE50(0);
    D_002E4F54->unk4 = 4;
    D_002E4FD0 = func_0025F090(0x100000);
    njSetTextureInfo(D_002E4FD8, D_002E4FD0, 0x900, 0x400, 0x200);
    njSetTextureName(D_002E4F58, D_002E4FD8, 0, 0x40800000);
    njLoadTexture(D_002E4F40);
    njSetTexture(D_002E4F40);
    func_00251AA0(D_002E4FD0, 0x80008000, 0x40000);
    func_0025B510(0, D_002E4FD0, 0x40000000, 0);
    func_00251A08(0, 0);
}
