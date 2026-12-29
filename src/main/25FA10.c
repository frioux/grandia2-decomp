#include "common.h"

typedef struct {
    u64 data;
    u64 reg;
} A;

void gsPacketAddAdTag(A **p) {
    A *q = *p;

    q->data = ((u64)0x10000000 << 32) | 0x8000;
    q->reg = 0xE;
    q++;
    *p = q;
}

extern volatile s32 gsVblankCount;
extern volatile s32 gsVblankSinceSwap;
extern volatile s32 gsDisplayField;
extern volatile s32 gsSwapBothFields;
extern s32 gsSwapFrame;
extern s32 gsFrameCount;
extern u8 gsDoubleBuffer[];
extern u8 gsDoubleBuffer2[];

s32 SleepThread(void);
s32 dmaSync(s32, s32);
void sceGsSwapDBuff(void *, s32);
s32 vifPacketSend(void);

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
            sceGsSwapDBuff(gsDoubleBuffer, 0);
            sceGsSwapDBuff(gsDoubleBuffer2, 0);
        } else {
            sceGsSwapDBuff(gsDoubleBuffer, gsDisplayField);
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
