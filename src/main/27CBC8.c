/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

typedef struct tD_CHCR {
    u32 DIR : 1;
    u32 p0 : 1;
    u32 MOD : 2;
    u32 ASP : 2;
    u32 TTE : 1;
    u32 TIE : 1;
    u32 STR : 1;
    u32 p1 : 7;
    u32 TAG : 16;
} tD_CHCR;

typedef struct sceDmaChan {
    tD_CHCR chcr;
    u32 p0[3];
    void *madr;
    u32 p1[3];
    u32 qwc;
    u32 p2[3];
    void *tadr;
    u32 p3[3];
    void *as0;
    u32 p4[3];
    void *as1;
    u32 p5[3];
    u32 p6[4];
    u32 p7[4];
    void *sadr;
    u32 p8[3];
} sceDmaChan;
struct sceDmaChan;
s32 printf(const char *, ...);
s32 sceDmaWatch(volatile struct sceDmaChan *, void *, s32, s32);
extern char _sceDmaSyncTimeoutStr[];
s32 sceDmaWatch(volatile sceDmaChan *d, void *addr, s32 mode, s32 timeout) {
    if (mode == 1) {
        return d->madr < addr;
    }
    if (timeout == 0) {
        timeout = 0x1000000;
    }
    while (d->madr < addr) {
        if (--timeout < 0) {
            printf(_sceDmaSyncTimeoutStr);
            {
                tD_CHCR c = d->chcr, t;

                if (c.STR) {
                    do {
                        t = c;
                        t.STR = 0;
                        c = t;
                    } while (c.STR);
                    d->chcr = t;
                }
            }
        }
    }
    return 0;
}
