#include "movie.h"

extern s32 WaitSema(s32);
extern s32 SignalSema(s32);
extern s32 printf(const char *, ...);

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
