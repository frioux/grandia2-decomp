/* Sony's libgraph structures. */
#ifndef SCE_GS_H
#define SCE_GS_H

#include "common.h"

typedef unsigned int u128 __attribute__((mode(TI)));

/* What sceGsResetGraph set up, and the vsync callback. */
typedef struct sceGsGParam {
    s16 inter;
    s16 omode;
    s16 ffmode;
    s16 revision;
    s32 vsyncCallbackSet;
    s32 vsyncHandlerId;
} sceGsGParam;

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
} sceGifTag;

/* The fields of a frame buffer register that are set on their own. */
typedef struct {
    u64 FBP : 9;
    u64 rest : 55;
} sceGsFbp;

/* The display registers. */
typedef struct {
    u64 pmode;
    u64 smode2;
    u64 dispfb;
    u64 display;
    u64 bgcolor;
} sceGsDispEnv;

/* The drawing registers, each followed by its number. */
typedef struct {
    union {
        u64 d;
        struct {
            u64 FBP : 9;
            u64 rest : 55;
        } f;
    } frame;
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
} sceGsDrawEnv;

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
} sceGsClear;

typedef struct {
    sceGsDispEnv disp[2];
    sceGifTag giftag0;
    sceGsDrawEnv draw0;
    sceGsClear clear0;
    sceGifTag giftag1;
    sceGsDrawEnv draw1;
    sceGsClear clear1;
} sceGsDBuff;

typedef struct {
    sceGifTag giftag0;
    u64 bitbltbuf;
    u64 bitbltbufaddr;
    u64 trxpos;
    u64 trxposaddr;
    u64 trxreg;
    u64 trxregaddr;
    u64 trxdir;
    u64 trxdiraddr;
    sceGifTag giftag1;
} sceGsLoadImage;

typedef struct {
    u64 SBP : 14;
    u64 pad14 : 2;
    u64 SBW : 6;
    u64 pad22 : 2;
    u64 SPSM : 6;
    u64 pad30 : 2;
    u64 DBP : 14;
    u64 pad46 : 2;
    u64 DBW : 6;
    u64 pad54 : 2;
    u64 DPSM : 6;
    u64 pad62 : 2;
} sceGsBitbltbuf;

typedef struct {
    u64 RRW : 12;
    u64 pad12 : 20;
    u64 RRH : 12;
    u64 pad44 : 20;
} sceGsTrxreg;

typedef struct {
    u32 vifcode[4];
    sceGifTag giftag;
    union {
        u64 d;
        sceGsBitbltbuf f;
    } bitbltbuf;
    u64 bitbltbufaddr;
    u64 trxpos;
    u64 trxposaddr;
    union {
        u64 d;
        sceGsTrxreg f;
    } trxreg;
    u64 trxregaddr;
    u64 finish;
    u64 finishaddr;
    u64 trxdir;
    u64 trxdiraddr;
} sceGsStoreImage;

#endif
