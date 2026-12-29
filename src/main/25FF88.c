#include "common.h"

extern u64 D_0040FB70;

u64 gsGetZbufPage(void) {
    return D_0040FB70 & 0x1FF;
}

typedef struct {
    u64 FBP : 9;
    u64 rest : 55;
} Frame;

typedef struct {
    u64 SCAX0 : 11;
    u64 pad0 : 5;
    u64 SCAX1 : 11;
    u64 pad1 : 5;
    u64 SCAY0 : 11;
    u64 pad2 : 5;
    u64 SCAY1 : 11;
    u64 pad3 : 5;
} Scissor;

typedef struct {
    u64 pmode;
    u64 smode2;
    Frame dispfb;
    u64 display;
    u64 bgcolor;
} Disp;

typedef struct {
    Frame frame;
    u64 frameaddr;
    Frame zbuf;
    u64 zbufaddr;
    u64 xyoffset;
    u64 xyoffsetaddr;
    Scissor scissor;
    u64 other[9];
} Draw;

typedef struct {
    Disp disp[2];
    u64 giftag0[2];
    Draw draw0;
    u64 clear0[12];
    u64 giftag1[2];
    Draw draw1;
    u64 clear1[12];
} DBuff;

extern DBuff gsDoubleBuffer;
extern DBuff gsDoubleBuffer2;
extern volatile s32 gsDisplayField;
void sceGsResetGraph(s16, s16, s16, s16);
void sceGsSetDefDBuff(DBuff *, s16, s16, s16, s16, s16, s16);
void movSetScreenSize(s32, s32);
void gsSetClearColor(s32, s32, s32, s32);
void FlushCache(s32);
s32 sceGsSyncV(s32);
void sceGsSyncPath(s32, s16);
void sceGsSwapDBuff(DBuff *, s32);

/* set up the two 640x448 display buffer pairs */
void gsInitDisplay(void) {
    sceGsResetGraph(0, 1, 2, 0);
    sceGsSetDefDBuff(&gsDoubleBuffer, 0, 0x280, 0x1C0, 2, 0x3A, 1);
    sceGsSetDefDBuff(&gsDoubleBuffer2, 0, 0x280, 0x1C0, 2, 0x3A, 0);
    gsDoubleBuffer.disp[0].dispfb.FBP = 0;
    gsDoubleBuffer.disp[1].dispfb.FBP = 0x8C;
    gsDoubleBuffer.draw0.frame.FBP = 0x8C;
    gsDoubleBuffer.draw1.frame.FBP = 0;
    gsDoubleBuffer.draw0.zbuf.FBP = 0x118;
    gsDoubleBuffer.draw1.zbuf.FBP = 0x118;
    gsDoubleBuffer.draw0.scissor.SCAX0 = 0;
    gsDoubleBuffer.draw0.scissor.SCAY0 = 0;
    gsDoubleBuffer.draw0.scissor.SCAX1 = 0x27F;
    gsDoubleBuffer.draw0.scissor.SCAY1 = 0x1BF;
    gsDoubleBuffer.draw1.scissor.SCAX0 = 0;
    gsDoubleBuffer.draw1.scissor.SCAY0 = 0;
    gsDoubleBuffer.draw1.scissor.SCAX1 = 0x27F;
    gsDoubleBuffer.draw1.scissor.SCAY1 = 0x1BF;
    gsDoubleBuffer2.disp[0].dispfb.FBP = 0;
    gsDoubleBuffer2.disp[1].dispfb.FBP = 0;
    gsDoubleBuffer2.draw0.frame.FBP = 0;
    gsDoubleBuffer2.draw1.frame.FBP = 0;
    gsDoubleBuffer2.draw0.zbuf.FBP = 0x118;
    gsDoubleBuffer2.draw1.zbuf.FBP = 0x118;
    gsDoubleBuffer2.draw0.scissor.SCAX0 = 0;
    gsDoubleBuffer2.draw0.scissor.SCAY0 = 0;
    gsDoubleBuffer2.draw0.scissor.SCAX1 = 0x27F;
    gsDoubleBuffer2.draw0.scissor.SCAY1 = 0x1BF;
    gsDoubleBuffer2.draw1.scissor.SCAX0 = 0;
    gsDoubleBuffer2.draw1.scissor.SCAY0 = 0;
    gsDoubleBuffer2.draw1.scissor.SCAX1 = 0x27F;
    gsDoubleBuffer2.draw1.scissor.SCAY1 = 0x1BF;
    movSetScreenSize(0x280, 0x1C0);
    gsSetClearColor(0, 0, 0, 0x80);
    FlushCache(0);
    gsDisplayField = sceGsSyncV(0) == 0;
    sceGsSyncPath(0, 0);
    sceGsSwapDBuff(&gsDoubleBuffer, 0);
    sceGsSyncPath(0, 0);
    sceGsSwapDBuff(&gsDoubleBuffer, 1);
}
