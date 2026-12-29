/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* libdma: the DMA controller's channels, their settings and waits. */
#include "common.h"
#include "sce_dma.h"

/* volatile in delay slots */

#define D_CTRL (*(volatile u32 *)0x1000E000)
#define D_STAT (*(volatile u32 *)0x1000E010)
#define D_PCR (*(volatile u32 *)0x1000E020)
#define D_SQWC (*(volatile u32 *)0x1000E030)
#define D_RBSR (*(volatile u32 *)0x1000E040)
#define D_RBOR (*(void *volatile *)0x1000E050)
#define D_STADR (*(volatile s32 *)0x1000E060)

#define SYNC_TIMEOUT 0x1000000
#define CHCR_STR 0x100
#define CHCR(d) (*(volatile u32 *)&(d)->chcr)

extern volatile sceDmaChan *_sceDmaChanTable[10];
extern s32 _sceDmaChanHasTag[10];
extern s32 _sceDmaDebugMode;
extern u8 _sceDmaStsTable[];
extern u8 _sceDmaStdTable[];
extern u8 _sceDmaMfdTable[];
extern sceDmaEnv _sceDmaEnv;
extern char _sceDmaSyncTimeoutStr[];
extern char _sceDmaSendMStr[];
extern char _sceDmaSyncNStr[];
extern char _sceDmaLastSyncTimeStr[];
extern char _sceDmaCallbackStr[];

s32 printf(const char *, ...);
s32 sceDmaPutEnv(sceDmaEnv *env);

void _sceDmaBzero(s8 *p, s32 size) {
    s32 i;

    for (i = size - 1; i != -1; i--) {
        *p++ = 0;
    }
}

volatile sceDmaChan *sceDmaGetChan(u32 id) {
    if (id < 10) {
        return _sceDmaChanTable[id];
    }
    return NULL;
}

s32 sceDmaReset(s32 enable) {
    sceDmaEnv env;
    s32 i;
    s32 enabled;

    enabled = D_CTRL & 1;
    for (i = 0; i < 10; i++) {
        if (_sceDmaChanHasTag[i] != 0) {
            _sceDmaChanTable[i]->sadr = 0;
            CHCR(_sceDmaChanTable[i]) = 0;
            _sceDmaChanTable[i]->tadr = 0;
            _sceDmaChanTable[i]->madr = 0;
            _sceDmaChanTable[i]->asr1 = 0;
            _sceDmaChanTable[i]->asr0 = 0;
        }
    }
    D_STAT = 0xFF1F;
    D_STAT &= 0xFF1F0000;
    _sceDmaBzero((s8 *)&env, sizeof(env));
    sceDmaPutEnv(&env);
    if (enable == 1) {
        D_CTRL |= 1;
    }
    return enabled;
}

s32 sceDmaDebug(s32 value) {
    s32 old = _sceDmaDebugMode;

    _sceDmaDebugMode = value;
    return old;
}

s32 sceDmaPutEnv(sceDmaEnv *env) {
    u32 ctrl = D_CTRL;
    u32 pcr = D_PCR;
    u32 sqwc = D_SQWC;
    void *rbor = D_RBOR;
    u32 rbsr = D_RBSR;

    if (env->sts >= 10) {
        return -1;
    }
    if (env->std >= 10) {
        return -2;
    }
    if (env->mfd >= 10) {
        return -3;
    }
    if (env->rcycle >= 7) {
        return -4;
    }
    ctrl = (ctrl & 0xFFFFFFCF) | (_sceDmaStsTable[env->sts] << 4);
    ctrl = (ctrl & 0xFFFFFF3F) | (_sceDmaStdTable[env->std] << 6);
    ctrl = (ctrl & 0xFFFFFFF3) | (_sceDmaMfdTable[env->mfd] << 2);
    if (env->rcycle) {
        ctrl |= 2;
        ctrl = (ctrl & 0xFFFFFCFF) | ((env->rcycle - 1) << 8);
    } else {
        ctrl &= 0xFFFFFFFD;
    }
    pcr = (env->express << 16) | env->notify;
    sqwc = (env->tqwc << 16) | env->sqwc;
    rbor = env->rbadr;
    rbsr = env->rbmsk;
    D_CTRL = ctrl;
    D_PCR = pcr;
    D_SQWC = sqwc;
    D_RBOR = rbor;
    D_RBSR = rbsr;
    _sceDmaEnv = *env;
    return 0;
}

sceDmaEnv sceDmaGetEnv(void) {
    return _sceDmaEnv;
}

s32 sceDmaPutStallAddr(u32 addr) {
    s32 old = D_STADR;

    if (addr != 0xFFFFFFFF) {
        D_STADR = addr;
    }
    return old;
}

void sceDmaSend(sceDmaChan *d, void *tag) {
    s32 timeout = SYNC_TIMEOUT;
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
    if (d->tadr != (void *)-1) {
        d->tadr = tag;
    }
    d->qwc = 0;
    {
        tD_CHCR c = d->chcr;
        c.MOD = 1;
        c.DIR = 1;
        c.STR = 1;
        d->chcr = c;
    }
}

void sceDmaSendN(sceDmaChan *d, void *addr, u32 size) {
    s32 timeout = SYNC_TIMEOUT;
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

void sceDmaSendI(sceDmaChan *d, void *addr, u32 size) {
    s32 timeout = SYNC_TIMEOUT;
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
        c.MOD = 2;
        c.DIR = 1;
        c.STR = 1;
        d->chcr = c;
    }
}

void sceDmaRecv(sceDmaChan *d) {
    s32 timeout = SYNC_TIMEOUT;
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
    d->qwc = 0;
    {
        tD_CHCR c = d->chcr;
        c.MOD = 1;
        c.DIR = 0;
        c.STR = 1;
        d->chcr = c;
    }
}

void sceDmaRecvN(sceDmaChan *d, void *addr, u32 size) {
    s32 timeout = SYNC_TIMEOUT;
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
        c.DIR = 0;
        c.STR = 1;
        d->chcr = c;
    }
}

void sceDmaRecvI(sceDmaChan *d, void *addr, u32 size) {
    s32 timeout = SYNC_TIMEOUT;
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
        c.MOD = 2;
        c.DIR = 0;
        c.STR = 1;
        d->chcr = c;
    }
}

void sceDmaSendM(void) {
    printf(_sceDmaSendMStr);
}

s32 sceDmaSync(volatile sceDmaChan *d, s32 mode, s32 timeout) {
    if (mode == 1) {
        return (CHCR(d) >> 8) & 1;
    }
    if (timeout == 0) {
        timeout = SYNC_TIMEOUT;
    }
    while (CHCR(d) & CHCR_STR) {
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

s32 sceDmaSyncN(void) {
    printf(_sceDmaSyncNStr);
    return 0;
}

void sceDmaLastSyncTime(void) {
    printf(_sceDmaLastSyncTimeStr);
}

/* Takes bit 8 of a flag word, clearing it. */
s32 func_0027CCD0(u32 *flags) {
    s32 old = *flags;
    s16 taken;

    *flags = old & ~0x100;
    taken = old >> 8; /* the disc narrows before masking */
    return taken & 1;
}

/* Takes bit 8 of a flag word, clearing it. */
s32 func_0027CCF0(u32 *flags) {
    s32 old = *flags;
    s16 taken;

    *flags = old & ~0x100;
    taken = old >> 8; /* the disc narrows before masking */
    return taken & 1;
}

s32 sceDmaCallback(void) {
    printf(_sceDmaCallbackStr);
    return 0;
}
