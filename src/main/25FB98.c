#include "common.h"

extern volatile s32 gsSwapBothFields;

void func_0025FB98(void) {
    gsSwapBothFields = 0x1C;
}

extern void func_0025FCF8(void);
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
    func_0025FCF8();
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
