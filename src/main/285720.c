/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

/* volatile in delay slots */

typedef unsigned int u128 __attribute__((mode(TI)));

extern u128 sceGsResetPackets[];

void sceGsResetPath(void) {
    register u32 t __asm__("$4");

    *(volatile u32 *)0x10003C10 = 1;
    *(volatile u32 *)0x10003C20 = 2;
    t = 0;
    __asm__ volatile("sync");
    __asm__ volatile("cfc2.ni %0, $vi28" : "=r"(t) : "0"(t));
    t |= 0x200;
    __asm__ volatile("ctc2.ni %0, $vi28" : : "r"(t));
    __asm__ volatile("sync.p");
    *(volatile u128 *)0x10005000 = sceGsResetPackets[0];
    *(volatile u128 *)0x10005000 = sceGsResetPackets[1];
    *(volatile u32 *)0x10003000 = 1;
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
} Info;
typedef struct {
    u64 FBP : 9;
    u64 rest : 55;
} BasePointer;
typedef struct {
    u64 pmode;
    u64 smode2;
    BasePointer dispfb;
    u64 display;
    u64 bgcolor;
} DispEnv;
typedef struct {
    u64 NLOOP : 15;
    u64 EOP : 1;
    u64 pad16 : 16;
    u64 id : 14;
    u64 PRE : 1;
    u64 PRIM : 11;
    u64 FLG : 2;
    u64 NREG : 4;
    u64 REGS0 : 4;
    u64 REGS1 : 4;
    u64 REGS2 : 4;
    u64 REGS3 : 4;
    u64 REGS4 : 4;
    u64 REGS5 : 4;
    u64 REGS6 : 4;
    u64 REGS7 : 4;
    u64 REGS8 : 4;
    u64 REGS9 : 4;
    u64 REGS10 : 4;
    u64 REGS11 : 4;
    u64 REGS12 : 4;
    u64 REGS13 : 4;
    u64 REGS14 : 4;
    u64 REGS15 : 4;
} GifTag;
typedef struct {
    BasePointer frame;
    u64 frameaddr;
    u64 zbuf;
    u64 zbufaddr;
    u64 xyoffset;
    u64 xyoffsetaddr;
    u64 scissor;
    u64 scissoraddr;
    u64 prmodecont;
    u64 prmodecontaddr;
    u64 colclamp;
    u64 colclampaddr;
    u64 dthe;
    u64 dtheaddr;
    u64 test;
    u64 testaddr;
} DrawEnv;
typedef struct {
    u64 testa;
    u64 testaaddr;
    u64 prim;
    u64 primaddr;
    u64 rgbaq;
    u64 rgbaqaddr;
    u64 xyz2a;
    u64 xyz2aaddr;
    u64 xyz2b;
    u64 xyz2baddr;
    u64 testb;
    u64 testbaddr;
} Clear;
typedef struct {
    DispEnv disp[2];
    GifTag giftag0;
    DrawEnv draw0;
    Clear clear0;
    GifTag giftag1;
    DrawEnv draw1;
    Clear clear1;
} DBuff;

Info *sceGsGetGParam(void);
void sceGsDefDispEnv(DispEnv *, s16, s16, s16, s16, s16);
s16 sceGszbufaddr(s16, s16, s16);
s32 sceGsSetDefDrawEnv(DrawEnv *, s16, s16, s16, s16, s16);
s32 sceGsSetDefClear(Clear *, s16, s16, s16, s16, s16, u8, u8, u8, u8, u32);

void sceGsSetDefDBuff(DBuff *db, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm, s16 clear) {
    Info *gp;
    s16 fbp;
    s32 half;

    gp = sceGsGetGParam();
    sceGsDefDispEnv(&db->disp[0], psm, w, h, 0, 0);
    sceGsDefDispEnv(&db->disp[1], psm, w, h, 0, 0);
    sceGsSetDefDrawEnv(&db->draw0, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv(&db->draw1, psm, w, h, ztest, zpsm);
    if (clear != 0) {
        sceGsSetDefClear(&db->clear0, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, 0, 0, 0, 0, 0);
        sceGsSetDefClear(&db->clear1, ztest, 2048 - (w >> 1), 2048 - (h >> 1), w, h, 0, 0, 0, 0, 0);
    }
    *(u128 *)&db->giftag0 = 0;
    *(u128 *)&db->giftag1 = 0;
    db->giftag0.NLOOP = clear ? 14 : 8;
    db->giftag0.EOP = 1;
    db->giftag0.NREG = 1;
    db->giftag0.REGS0 = 0xE;
    db->giftag1.NLOOP = clear ? 14 : 8;
    db->giftag1.EOP = 1;
    db->giftag1.NREG = 1;
    db->giftag1.REGS0 = 0xE;
    fbp = sceGszbufaddr(psm, w, h);
    if ((*(u64 *) gp & 0x0000FFFF0000FFFFLL) == 0x100000001LL || gp->unk0 == 0) {
        half = fbp >> 1;
        db->disp[1].dispfb.FBP = half;
        db->draw0.frame.FBP = fbp >> 1;
    }
}
