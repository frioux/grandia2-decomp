/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 305: sceGsSetDefDBuff; register allocation in the interlace test and the order of the two frame pointer stores differ. */
#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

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
    u64 REGS : 60;
} GifTag;

typedef struct {
    u64 FBP : 9;
    u64 rest : 55;
} Fb;

typedef struct {
    u64 pmode;
    u64 smode2;
    Fb dispfb;
    u64 display;
    u64 bgcolor;
} DispEnv;

typedef struct {
    Fb frame;
    u64 other[15];
} DrawEnv;

typedef struct {
    u64 reg[12];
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

typedef struct {
    s16 inter;
    s16 omode;
    s16 ffmode;
} __attribute__((aligned(8))) GParam;

GParam *sceGsGetGParam(void);
void sceGsDefDispEnv(DispEnv *, s16, s16, s16, s16, s16);
s32 sceGsSetDefDrawEnv(DrawEnv *, s16, s16, s16, s16, s16);
s32 sceGsSetDefClear(Clear *, s16, s16, s16, s16, s16, u8, u8, u8, u8, u32);
s16 func_00286C98(s16, s16, s16);

void func_00285788(DBuff *db, s16 psm, s16 w, s16 h, s16 ztest, s16 zpsm, s16 clear) {
    GParam *gp;
    s16 zbp;

    gp = sceGsGetGParam();
    sceGsDefDispEnv(&db->disp[0], psm, w, h, 0, 0);
    sceGsDefDispEnv(&db->disp[1], psm, w, h, 0, 0);
    sceGsSetDefDrawEnv(&db->draw0, psm, w, h, ztest, zpsm);
    sceGsSetDefDrawEnv(&db->draw1, psm, w, h, ztest, zpsm);
    if (clear) {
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
    zbp = func_00286C98(psm, w, h);
    if ((gp->inter == 1 && gp->ffmode == 1) || gp->inter == 0) {
        db->disp[1].dispfb.FBP = (s16)(zbp >>= 1);
        db->draw0.frame.FBP = zbp;
    }
}
