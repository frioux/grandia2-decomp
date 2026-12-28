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
s32 printf(const char *, ...);

typedef struct {
    volatile tD_CHCR chcr;
    u32 p0[3];
    void *madr;
    u32 p1[3];
    u32 qwc;
    u32 p2[3];
    void *tadr;
} DmaChan;
extern char _sceDmaSyncTimeoutStr[];
void sceDmaSendN(DmaChan *d, void *addr, u32 size) {
    s32 timeout = 0x1000000;
    tD_CHCR w;

    while (w = d->chcr, w.STR) {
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
    if (d->madr != (void *)-1) {
        d->madr = addr;
    }
    d->qwc = size;
    {
        tD_CHCR c = d->chcr;
        c.MOD = 0;
        c.DIR = 1;
        c.STR = 1;
        d->chcr = c;
    }
}
