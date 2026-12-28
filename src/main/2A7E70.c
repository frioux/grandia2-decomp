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

typedef struct Queue {
    u8 pad0[0x14];
    struct Queue *next;
} Queue;

typedef struct {
    u8 unk0[0x28];
    Queue *active_queue;
} RpcData;

extern RpcData _sceSifRpcData;

Queue *sceSifRemoveRpcQueue(Queue *queue) {
    Queue *p;

    disable();
    p = _sceSifRpcData.active_queue;
    if (p == queue) {
        _sceSifRpcData.active_queue = p->next;
    } else {
        for (; p != 0; p = p->next) {
            if (p->next == queue) {
                p->next = queue->next;
                break;
            }
        }
    }
    __asm__ volatile("ei");
    return p;
}
