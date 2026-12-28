/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

static inline void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

typedef struct Request {
    u8 pad0[0x3C];
    struct Request *next;
} Request;

typedef struct {
    s32 thread;
    s32 active;
    void *link;
    Request *start;
} Queue;

Request *sceSifGetNextRequest(Queue *queue) {
    Request *p;

    disable();
    p = queue->start;
    if (p == 0) {
        queue->active = 0;
    } else {
        queue->active = 1;
        queue->start = p->next;
    }
    __asm__ volatile("ei");
    return p;
}
