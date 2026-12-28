/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

/* volatile in delay slots */

static inline void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

typedef struct Queue {
    s32 thread;
    s32 active;
    void *link;
    void *start;
    void *end;
    struct Queue *next;
} Queue;

typedef struct {
    u8 unk0[0x28];
    Queue *active_queue;
} RpcData;

extern RpcData _sceSifRpcData;

void sceSifSetRpcQueue(Queue *queue, s32 thread) {
    Queue *p;

    disable();
    queue->thread = thread;
    queue->active = 0;
    queue->link = 0;
    queue->start = 0;
    queue->end = 0;
    queue->next = 0;
    if (_sceSifRpcData.active_queue == 0) {
        _sceSifRpcData.active_queue = queue;
    } else {
        for (p = _sceSifRpcData.active_queue; p->next != 0; p = p->next) {
        }
        p->next = queue;
    }
    __asm__ volatile("ei");
}
