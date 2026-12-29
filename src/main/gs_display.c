/* The display: double buffers, the swap thread, the zoom transition. */
#include "common.h"

typedef struct {
    u64 data;
    u64 reg;
} __attribute__((aligned(8))) A;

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

typedef struct {
    s32 status;
    void (*entry)(void);
    void *stack;
    s32 stackSize;
    void *gp;
    s32 priority;
    s32 init_priority;
    s32 attr;
    s32 option;
    s32 pad[2];
} ThreadParam;

extern volatile s32 gsVblankCount, gsVblankSinceSwap, gsDisplayField;
extern volatile s32 gsSwapBothFields;
extern s32 gsSwapFrame;
extern s32 gsFrameCount;
extern DBuff gsDoubleBuffer;
extern DBuff gsDoubleBuffer2;
s32 SleepThread(void);
s32 dmaSync(s32, s32);
void sceGsSwapDBuff(DBuff *, s32);
s32 vifPacketSend(void);
extern void vifWaitPacketSent(void);
extern void videoPktPost(void);
extern void vifCloseDmaTag(void);
extern void vifPacketEnd(void);
extern s32 vifPacketBegin(void);
extern void vifAddCntTag(void);
extern void DisableIntc(s32);
extern s32 EnableIntc(s32);
extern void WakeupThread(s32);
extern void printf(const char *, ...);
extern s32 gsSwapTimerCount;
extern s32 gsSwapThreadId;
extern char D_003FD5E0[];
extern u64 gsBothFieldsPacket[];
void vifDirectBegin(void);
void vifDirectAddQwords(void *, s32);
void vifDirectEnd(void);
extern u64 gsClearColorReg[];
extern u64 gsZbufReg;
void sceGsResetGraph(s16, s16, s16, s16);
void sceGsSetDefDBuff(DBuff *, s16, s16, s16, s16, s16, s16);
void movSetScreenSize(s32, s32);
void FlushCache(s32);
s32 sceGsSyncV(s32);
void sceGsSyncPath(s32, s16);
extern u8 gsSwapThreadStack[];
extern u8 threadGp[];
extern s32 CreateThread(ThreadParam *);
extern void StartThread(s32, s32);
extern char D_003FD5F8[];
extern void D_0025FB68(void);
extern void AddIntcHandler(s32, void (*)(void), s32);

void gsZoomTransitionDraw(void);
u64 gsGetZbufPage(s32 unused);

void gsPacketAddAdTag(A **p) {
    A *q = *p;

    q->data = ((u64)0x10000000 << 32) | 0x8000;
    q->reg = 0xE;
    q++;
    *p = q;
}

/* the thread that swaps the display buffers */
void gsSwapThread(void) {
    for (;;) {
        s32 i;
        SleepThread();
        gsDisplayField = gsFrameCount & 1;
        if (dmaSync(1, 0)) {
            gsVblankSinceSwap = 0;
            while (dmaSync(1, 0)) {
                while (gsVblankSinceSwap == 0) {
                    for (i = 0; (i < 10) && (gsVblankSinceSwap == 0); i++) {
                    }
                }
            }
        }
        if (gsSwapBothFields) {
            sceGsSwapDBuff(&gsDoubleBuffer, 0);
            sceGsSwapDBuff(&gsDoubleBuffer2, 0);
        } else {
            sceGsSwapDBuff(&gsDoubleBuffer, gsDisplayField);
        }
        vifPacketSend();
        gsSwapFrame = gsFrameCount;
    }
}

/* the vblank handler that wakes it */
s32 gsVblankHandler(void) {
    gsVblankCount++;
    gsVblankSinceSwap++;
    asm volatile("sync; ei");
    return 0;
}

void gsZoomTransitionStart(void) {
    gsSwapBothFields = 0x1C;
}

void gsSwapBuffers(void) {
    s32 i;
    gsVblankSinceSwap = 0;
    gsZoomTransitionDraw();
    vifWaitPacketSent();
    DisableIntc(2);
    videoPktPost();
    vifCloseDmaTag();
    vifPacketEnd();
    EnableIntc(2);
    gsSwapTimerCount = *((volatile s32 *) 0x10000000);
    while (gsVblankSinceSwap == 0) {
        for (i = 0; i < 10; i++) {
            if (gsVblankSinceSwap != 0) {
                break;
            }
        }
    }
    WakeupThread(gsSwapThreadId);
    gsVblankSinceSwap = 0;
    DisableIntc(2);
    if (vifPacketBegin() == (-1)) {
        printf(D_003FD5E0);
        while (1) {
        }
    }
    vifAddCntTag();
    EnableIntc(2);
    *((volatile s32 *) 0x10000000) = 0;
    gsFrameCount++;
}

void gsZoomTransitionDraw(void) {
    u64 *p;
    s32 count;
    if (gsSwapBothFields == 0) {
        return;
    }
    p = gsBothFieldsPacket;
    p[0] = 0x1000000000000008;
    p[1] = 0xE;
    p += 2;
    gsSwapBothFields--;
    p[1] = 0x3F;
    do {
    } while (0); /* matching quirk */
    p[0] = 0;
    p += 2;
    p[0] = gsGetZbufPage(count) | (((u64) 0x9D00) << 17);
    p[1] = 0x4E;
    p += 2;
    p[0] = 0x30000;
    p[1] = 0x47;
    p += 2;
    p[0] = 1;
    p[1] = 0x1A;
    p += 2;
    p[0] = 0x14;
    p[1] = 0x3B;
    p += 2;
    p[0] = 0x44;
    p[1] = 0x42;
    p += 2;
    p[0] = 0x60;
    p[1] = 0x14;
    p += 2;
    p[0] = 0xEA8028000;
    p[1] = 6;
    p += 2;
    p[0] = 0x50AB400000000001;
    p[1] = 0x41343;
    p += 2;
    ((s32 *) p)[0] = gsSwapBothFields << 4;
    ((s32 *) p)[1] = 0;
    ((s32 *) p)[2] = 0;
    ((s32 *) p)[3] = 0;
    p += 2;
    ((s32 *) p)[0] = 0x6B60;
    ((s32 *) p)[1] = 0x7170;
    ((s32 *) p)[2] = 0;
    ((s32 *) p)[3] = 0;
    p += 2;
    ((s32 *) p)[0] = (gsSwapBothFields + 0x264) << 4;
    ((s32 *) p)[1] = (gsSwapBothFields + 0x1A4) << 4;
    ((s32 *) p)[2] = 0;
    ((s32 *) p)[3] = 0;
    p += 2;
    ((s32 *) p)[0] = 0xFF;
    ((s32 *) p)[1] = 0xFF;
    ((s32 *) p)[2] = 0xFF;
    ((s32 *) p)[3] = 0x80;
    p += 2;
    ((s32 *) p)[0] = 0x94A0;
    ((s32 *) p)[1] = 0x8EA0;
    ((s32 *) p)[2] = 0;
    ((s32 *) p)[3] = 0;
    p += 2;
    p[1] = 0xE;
    p[0] = 0x1000000000008001;
    p += 2;
    p[1] = 0x3F;
    p[0] = 0;
    vifDirectBegin();
    p += 2;
    count = (p - gsBothFieldsPacket) >> 1;
    vifDirectAddQwords(gsBothFieldsPacket, count);
    vifDirectEnd();
}

void gsSetClearColor(u8 r, u8 g, u8 b, u8 a) {
    u64 c = (u64) r | ((u64) g << 8) | ((u64) b << 16) | ((u64) a << 24) | ((u64) 0x3F800000 << 32);
    gsClearColorReg[0] = c;
    gsClearColorReg[30] = c;
}

u64 gsGetZbufPage(s32 unused) {
    return gsZbufReg & 0x1FF;
}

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

void gsSwapThreadInit(void) {
    ThreadParam p;
    s32 id;

    gsVblankCount = 0;
    gsVblankSinceSwap = 0;
    gsDisplayField = 0;
    gsFrameCount = 0;
    gsSwapBothFields = 0;
    gsInitDisplay();
    p.entry = gsSwapThread;
    p.stack = gsSwapThreadStack;
    p.stackSize = 0x800;
    p.priority = 1;
    p.gp = threadGp;
    p.option = 0;
    id = CreateThread(&p);
    gsSwapThreadId = id;
    StartThread(id, 0);
    if (vifPacketBegin() == -1) {
        printf(D_003FD5F8);
        for (;;) {
        }
    }
    vifAddCntTag();
    AddIntcHandler(2, D_0025FB68, 0);
    EnableIntc(2);
}
