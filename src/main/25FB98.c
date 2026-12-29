#include "common.h"

extern volatile s32 gsSwapBothFields;

void gsZoomTransitionStart(void) {
    gsSwapBothFields = 0x1C;
}

extern void gsZoomTransitionDraw(void);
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
extern volatile s32 gsVblankSinceSwap;
extern s32 gsSwapTimerCount;
extern s32 gsFrameCount;
extern s32 gsSwapThreadId;
extern char D_003FD5E0[];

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

extern volatile s32 gsSwapBothFields;
extern u64 gsBothFieldsPacket[];

u64 gsGetZbufPage();
void vifDirectBegin(void);
void vifDirectAddQwords(void *, s32);
void vifDirectEnd(void);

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
