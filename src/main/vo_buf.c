/* The ring of decoded pictures. */
/* G: 8 */
#include "common.h"
#include "movie.h"

s32 voBufCreate(VoBuf *q, s32 base, s32 mem, s32 n) {
    s32 i;

    q->count = 0;
    q->base = (u8 *)base;
    q->size = n;
    q->write = 0;
    for (i = 0; i < n; i++) {
        q->tag[i] = (s32 *)(i * 0x1040 + mem);
        *q->tag[i] = 0;
    }
    return 0;
}

void voBufDelete(void) {
}

s32 voBufReset(VoBuf *q) {
    q->count = 0;
    q->write = 0;
    return 0;
}

s32 voBufIsFull(void *arg0) {
    return *(s32 *)((u8 *)(arg0) + 0x10) == *(s32 *)((u8 *)(arg0) + 0x14);
}

/* Interrupts off, retried until the CPU's status register agrees. */
static __inline__ void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

void voBufIncCount(VoBuf *q) {
    disable();
    *q->tag[q->write] = 2;
    q->count++;
    q->write = (q->write + 1) % q->size;
    __asm__ volatile("ei");
}

u8 *voBufGetData(VoBuf *q) {
    return voBufIsFull(q) != 0 ? 0 : q->base + q->write * 0x8C000;
}

s32 voBufIsEmpty(VoBuf *q) {
    return *(s32 *)&q->count == 0;
}

static inline u8 *data(VoBuf *q) {
    u8 *ret;

    if (voBufIsEmpty(q) == 0) {
        ret = q->base + (q->write - q->count + q->size) % q->size * 0x8C000;
    } else {
        ret = 0;
    }
    return ret;
}

static inline s32 head(VoBuf *q) {
    s32 ret;

    if (voBufIsEmpty(q) == 0) {
        ret = (s32)q->tag[(q->write - q->count + q->size) % q->size];
    } else {
        ret = 0;
    }
    return ret;
}

s32 voBufGetTag(VoBuf *q, u8 **out) {
    *out = data(q);
    return head(q);
}

void voBufDecCount(VoBuf *q) {
    if (q->count > 0) {
        q->count--;
    }
}
