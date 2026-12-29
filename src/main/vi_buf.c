/* The ring that feeds the picture decoder by DMA. */
#include "common.h"
#include "movie.h"

#define REG(a) (*(volatile u32 *)(a))
#define SREG(a) (*(volatile s32 *)(a))

struct MovTimeStamp;

struct ViBuf;

typedef struct {
    s32 unk0[7];
    s32 r[9];
    s32 sema;
    s32 busy;
} S;

void scTag2(s64 *, u32, s32, s32);
void setD3Chcr(s32);
extern void DeleteSema(s32);
void setD4Chcr(s32);
s32 CreateSema(SemaParam *);
extern s32 WaitSema(s32);
extern s32 SignalSema(s32);
extern s32 getFifoIndex(ViBuf *, u32);
extern s32 printf(const char *, ...);

s32 viBufCreate(ViBuf *p, u32 base, u32 tags, s32 n, MovTimeStamp *items, s32 nitems) {
    SemaParam sema;
    s32 i;
    MovTimeStamp *it;
    u32 b;
    u32 t;
    u32 mask;
    volatile u32 *enw;

    p->tag = (void *)((tags & 0x0FFFFFFF) | 0x20000000);
    p->data = (void *)base;
    p->n = n;
    p->buffSize = n << 11;
    p->isActive = 1;
    i = 0;
    p->dmaStart = 0;
    p->dmaN = 0;
    p->readBytes = 0;
    p->totalBytes = 0;

    do {
        do {
            do {
                p->ts = items;
            } while (0);
        } while (0);
    } while (0);
    p->nTs = nitems;
    p->countTs = 0;
    p->wtTs = 0;
    do {
        do {
            do {
                if (nitems > 0) {

                loop:
                    it = &items[i];
                    i++;
                    it->pts = -1;
                    it->pos = 0;
                    it->dts = -1;
                    it->len = 0;
                    if (i < nitems) {
                        goto loop;
                    }
                }
            } while (0);
        } while (0);
    } while (0);
    sema.initCount = 1;
    sema.maxCount = 1;
    p->sema = CreateSema(&sema);
    for (i = 0; i < p->n; i++) {
        scTag2(tags + i * 0x10, base + i * 0x800, 3, 0x80);
    }
    mask = 0x0FFFFFFF;
    enw = (volatile u32 *)0x1000F590;
    scTag2(tags + i * 0x10, tags & mask, 2, 0);
    b = (u32)p->data;
    t = (u32)p->tag;
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = b & mask;
    *(volatile u32 *)0x1000B430 = t & mask;
    *enw = 0x10000;
    setD4Chcr(5);
    *enw = 0;
    __asm__ volatile("sync");
    return 1;
}

s32 viBufReset(ViBuf *r) {
    s32 i;

    r->isActive = 1;
    r->dmaStart = 0;
    r->dmaN = 0;
    r->readBytes = 0;
    r->totalBytes = 0;
    r->env[0] = 0;
    r->env[1] = 0;
    r->env[2] = 0;
    r->env[3] = 0;
    for (i = 0; i < r->n; i++) {
        scTag2(&r->tag[i], (u32)(r->data + i * 2048), 3, 0x80);
    }
    scTag2(&r->tag[i], (u32)r->tag & 0xFFFFFFF, 2, 0);
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000B410 = (u32)r->data & 0xFFFFFFF;
    *(volatile u32 *)0x1000B430 = (u32)r->tag & 0xFFFFFFF;
    *(volatile u32 *)0x1000F590 = 0x10000;
    setD4Chcr(5);
    *(volatile u32 *)0x1000F590 = 0;
    __asm__ volatile("sync");
    return 1;
}

void viBufBeginPut(ViBuf *v, u8 **ptr1, s32 *len1, u8 **ptr2, s32 *len2) {
    s32 off;
    s32 avail;
    s32 room;
    s32 r;
    s32 t;
    s32 b;
    s32 s;
    s32 b2;

    WaitSema(v->sema);
    r = v->dmaN;
    t = r + 2;
    avail = ((v->n - t) << 11) - v->readBytes;
    off = (((v->dmaStart + r) << 11) + v->readBytes) % v->buffSize;
    room = v->buffSize - off;
    if (room >= avail) {
        b2 = (s32)v->data;
        *len1 = avail;
        *len2 = 0;
        *ptr1 = (u8 *)(b2 + off);
        *ptr2 = 0;
    } else {
        *len1 = room;
        b = (s32)v->data;
        s = v->buffSize;
        *ptr1 = (u8 *)(b + off);
        *ptr2 = (u8 *)b;
        *len2 = avail - (s - off);
    }
    SignalSema(v->sema);
}

void viBufEndPut(ViBuf *v, s32 size) {
    WaitSema(v->sema);
    v->readBytes += size;
    v->totalBytes += size;
    SignalSema(v->sema);
}

s32 viBufAddDMA(ViBuf *arg0) {
    s32 kick;
    s32 n;
    s32 i;
    s32 j;
    s32 mode;
    s32 idx;
    s32 done;
    s32 tail;
    s32 last;
    u32 madr;
    s32 cnt;
    s32 pos;
    s32 bytes;

    kick = 0;
    WaitSema(arg0->sema);
    if (arg0->isActive == 0) {
        return 0;
    }
    REG(0x1000F590) = 0x10000;
    setD4Chcr(5);
    REG(0x1000F590) = 0;
    __asm__ volatile("sync");
    madr = REG(0x1000B400);
    pos = getFifoIndex(arg0, REG(0x1000B410));
    cnt = arg0->n;
    done = (pos + cnt - arg0->dmaStart) % cnt;
    arg0->dmaStart = (arg0->dmaStart + done) % cnt;
    arg0->dmaN -= done;
    tail = arg0->dmaStart + arg0->dmaN;
    idx = tail % cnt;
    bytes = arg0->readBytes;
    n = bytes / 2048;
    arg0->readBytes = bytes - n * 2048;
    if (n > 0) {
        last = (tail - 1 + cnt) % cnt;
        scTag2(&arg0->tag[last], (u32)(arg0->data + last * 2048), 3, 0x80);
        kick = 1;
    }
    j = idx;
    for (i = 0; i < n; i++) {
        mode = (i == n - 1) ? 0 : 3;
        scTag2(&arg0->tag[j], (u32)(arg0->data + j * 2048), mode, 0x80);
        j = (j + 1) % arg0->n;
    }
    arg0->dmaN += n;
    if (arg0->dmaN != 0) {
        if (kick) {
            madr = (madr & 0x0FFFFFFF) | 0x30000000;
        }
        setD4Chcr(madr | 0x100);
    }
    SignalSema(arg0->sema);
    return 1;
}

s32 viBufStopDMA(ViBuf *s) {
    WaitSema(s->sema);
    s->isActive = 0;
    REG(0x1000F590) = 0x10000;
    setD4Chcr(5);
    REG(0x1000F590) = 0;
    __asm__ volatile("sync");
    s->env[0] = REG(0x1000B410);
    s->env[1] = REG(0x1000B430);
    s->env[2] = REG(0x1000B420);
    s->env[3] = REG(0x1000B400);
    while (REG(0x10002010) & 0xF0) {
    }
    REG(0x1000F590) = 0x10000;
    setD3Chcr(0);
    REG(0x1000F590) = 0;
    __asm__ volatile("sync");
    s->env[4] = REG(0x1000B010);
    s->env[5] = REG(0x1000B020);
    s->env[6] = REG(0x1000B000);
    s->env[7] = REG(0x10002020);
    s->env[8] = REG(0x10002010);
    SignalSema(s->sema);
    return 1;
}

s32 viBufRestartDMA(ViBuf *s) {
    u32 st;
    u32 madr;
    u32 qwc;
    u32 chcr;
    u32 tadr;
    u32 pcr;
    s32 n;
    s32 n2;
    s32 size;
    s32 id;
    s32 a;
    s32 b;
    u32 ie;

    st = s->env[7];
    pcr = st & 0x7F;
    madr = s->env[0] - (((st >> 16) & 3) + ((st >> 8) & 0xF)) * 16;
    qwc = s->env[2] + (((st >> 16) & 3) + ((st >> 8) & 0xF));
    chcr = s->env[3] | 0x100;
    tadr = s->env[1];
    WaitSema(s->sema);
    if (madr < (u32)s->data) {
        n = s->n;
        size = n << 11;
        qwc = ((u32)s->data - madr) >> 4;
        tadr = (u32)s->tag & 0x0FFFFFFF;
        madr += size;
        id = 0;
        if (s->env[0] != (u32)s->data) {
            id = (s->env[0] == (u32)s->data + size) ? 0 : 3;
        }
        chcr = (s->env[3] & 0x0FFFFFFF) | (id << 28) | 0x100;
        if ((n - s->dmaStart) % n < 0 || (n - s->dmaStart) % n >= s->dmaN) {
            s->dmaStart = n - 1;
            s->dmaN++;
        }
    } else {
        a = getFifoIndex(s, s->env[0]);
        b = getFifoIndex(s, madr);
        if (a != b) {
            n2 = s->n;
            qwc = ((u32)s->data + (a << 11) - madr) >> 4;
            tadr = ((a << 4) + (u32)s->tag) & 0x0FFFFFFF;
            id = ((u32)s->data + (s->env[0] - (u32)s->data) % (u32)(n2 << 11) == (u32)s->data + ((s->dmaStart + s->dmaN) % n2 << 11)) ? 0 : 3;
            chcr = (s->env[3] & 0x0FFFFFFF) | (id << 28) | 0x100;
            if ((b + n2 - s->dmaStart) % n2 < 0 || (b + n2 - s->dmaStart) % n2 >= s->dmaN) {
                s->dmaStart = b;
                s->dmaN++;
            }
        }
    }
    if (s->env[4] != 0 && s->env[5] != 0) {
        REG(0x1000B010) = s->env[4];
        REG(0x1000B020) = s->env[5];
        setD3Chcr(s->env[6] | 0x100);
    }
    if (s->dmaN != 0) {
        do {
        } while (SREG(0x10002010) < 0);
        REG(0x10002000) = pcr;
        do {
        } while (SREG(0x10002010) < 0);
    }
    REG(0x1000B410) = madr;
    REG(0x1000B430) = tadr;
    REG(0x1000B420) = qwc;
    if (s->dmaN != 0) {
        ie = chcr & 0x100;
        if (ie == 0) {
            REG(0x1000F590) = 0x10000;
        }
        setD4Chcr(chcr);
        if (ie == 0) {
            REG(0x1000F590) = 0;
            __asm__ volatile("sync");
        }
    }
    REG(0x10002010) = s->env[8];
    s->isActive = 1;
    SignalSema(s->sema);
    return 1;
}

s32 viBufDelete(S *s) {
    REG(0x1000F590) = 0x10000;
    setD4Chcr(5);
    REG(0x1000F590) = 0;
    __asm__ volatile("sync");
    REG(0x1000B420) = 0;
    REG(0x1000B410) = 0;
    REG(0x1000B430) = 0;
    DeleteSema(s->sema);
    return 1;
}

s32 viBufIsActive(void *arg0) {
    s32 temp_s1;

    WaitSema(*(s32 *)((u8 *)(arg0) + 0x40));
    temp_s1 = *(s32 *)((u8 *)(arg0) + 0x44);
    SignalSema(*(s32 *)((u8 *)(arg0) + 0x40));
    return temp_s1;
}

s32 viBufCount(void *arg0) {
    s32 temp_s1;

    WaitSema(*(s32 *)((u8 *)(arg0) + 0x40));
    temp_s1 = (*(s32 *)((u8 *)(arg0) + 0x10) << 0xB) + *(s32 *)((u8 *)(arg0) + 0x14);
    SignalSema(*(s32 *)((u8 *)(arg0) + 0x40));
    return temp_s1;
}

void viBufFlush(ViBuf *s) {
    WaitSema(s->sema);
    s->readBytes = (s->readBytes + 0x7FF) / 0x800 * 0x800;
    SignalSema(s->sema);
}

/* Whether a stream position falls inside one of the queued time stamp spans. */
s32 isPtsInRegion(ViBuf *q, s32 pos) {
    s32 found;
    s32 hit;
    s32 total;
    s32 n;
    s32 i;
    s32 end;
    MovTimeStamp *s;

    found = 0;
    hit = 0;
    total = q->n << 11;
    n = q->countTs;
    end = q->wtTs;
    if (n > 0) {
        for (i = 0; i < n && !found; i++) {
            s = &q->ts[(end - n + q->nTs + i) % q->nTs];

            if ((pos + total - s->pos) % total < s->len) {
                found = 1;
                hit = 1;
            }
        }
    }
    return hit;
}

s32 viBufModifyPts(ViBuf *arg0, MovTimeStamp *arg1) {
    s32 cont;
    s32 idx;
    s32 period;
    s32 n;
    s32 end;
    MovTimeStamp *e;

    cont = 1;
    idx = (arg0->wtTs - arg0->countTs + arg0->nTs) % arg0->nTs;
    period = arg0->n << 11;
    if (arg0->countTs > 0) {
        while (cont && (e = &arg0->ts[idx])->len != 0 && arg1->len != 0) {
            if (isPtsInRegion(arg0, arg1->pos) != 0) {
                if (e->pts >= 0) {
                    printf(STR_003FE940);
                    e->pts = -1;
                    e->dts = -1;
                    e->pos = 0;
                    e->len = 0;
                }
                n = arg0->countTs - 1;
                if (n < 0) {
                    n = 0;
                }
                arg0->countTs = n;
            } else {
                if ((e->pos + period - arg1->pos) % period < arg1->len) {
                    end = arg1->pos + arg1->len;
                    e->len -= end - e->pos;
                    e->pos = end;
                    if (e->len == 0) {
                        if (e->pts >= 0) {
                            printf(STR_003FE958);
                            e->pts = -1;
                            e->dts = -1;
                            e->pos = 0;
                            e->len = 0;
                        }
                        n = arg0->countTs - 1;
                        if (n < 0) {
                            n = 0;
                        }
                        arg0->countTs = n;
                    }
                } else {
                    cont = 0;
                }
                idx = (idx + 1) % arg0->nTs;
            }
        }
    }
    return 0;
}

s32 viBufPutTs(void *arg0, void *arg1) {
    s32 temp_a2;
    s32 var_s2;
    void *temp_v1;

    var_s2 = 0;
    WaitSema((*(s32 *)((u8 *)(arg0) + 0x40)));
    if ((*(s32 *)((u8 *)(arg0) + 0x58)) < (*(s32 *)((u8 *)(arg0) + 0x54))) {
        viBufModifyPts(arg0, arg1);
        var_s2 = 1;
        temp_a2 = (*(s32 *)((u8 *)(arg0) + 0x50));
        temp_v1 = ((*(s32 *)((u8 *)(arg0) + 0x5C)) * 0x18) + temp_a2;
        (*(s32 *)((u8 *)(temp_v1) + 0x10)) = (s32) (*(s32 *)((u8 *)(arg1) + 0x10));
        (*(s64 *)((u8 *)(temp_v1) + 0)) = (s64) (*(s64 *)((u8 *)(arg1) + 0));
        (*(s32 *)((u8 *)((((*(s32 *)((u8 *)(arg0) + 0x5C)) * 0x18) + temp_a2)) + 0x14)) = (s32) (*(s32 *)((u8 *)(arg1) + 0x14));
        (*(s64 *)((u8 *)(temp_v1) + 8)) = (s64) (*(s64 *)((u8 *)(arg1) + 8));
        (*(s32 *)((u8 *)(arg0) + 0x58)) = (s32) ((*(s32 *)((u8 *)(arg0) + 0x58)) + 1);
        (*(s32 *)((u8 *)(arg0) + 0x5C)) = (s32) ((s32) ((*(s32 *)((u8 *)(arg0) + 0x5C)) + 1) % (s32) (*(s32 *)((u8 *)(arg0) + 0x54)));
    }
    SignalSema((*(s32 *)((u8 *)(arg0) + 0x40)));
    return var_s2;
}

s32 viBufGetTs(ViBuf *arg0, MovTimeStamp *out) {
    s32 found;
    s32 skipped;
    s32 cur;
    u32 dma;
    s32 period;
    s32 x;
    s32 count;
    s32 i;
    MovTimeStamp *e;
    s32 base;

    found = 0;
    skipped = 0;
    cur = REG(0x1000B410);
    dma = REG(0x10002020);
    x = arg0->env[7] & 0x7F;
    period = arg0->n << 11;
    cur -= (((dma >> 16) & 3) + ((dma >> 8) & 0xF)) * 16;
    WaitSema(arg0->sema);
    out->pts = -1;
    out->dts = -1;
    cur += x >> 3;
    cur += period;
    cur -= (s32)arg0->data;
    cur = (u32)cur % (u32)period;
    count = arg0->countTs;
    base = arg0->wtTs;
    if (count > 0) {
        for (i = 0; i < count && !found; i++) {
            e = &arg0->ts[(base - count + arg0->nTs + i) % arg0->nTs];
            if ((cur + period - e->pos) % period < e->len) {
                if (e->pts >= 0) {
                    out->pts = e->pts;
                    out->dts = e->dts;
                    e->pts = -1;
                    e->dts = -1;
                }
                found = 1;
            } else {
                skipped++;
            }
        }
        arg0->countTs = count - (count < skipped ? count : skipped);
    }
    SignalSema(arg0->sema);
    return 1;
}
