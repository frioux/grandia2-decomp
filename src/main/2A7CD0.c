/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

/* volatile in delay slots */
#pragma nosched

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

typedef struct Server {
    u32 command;
    void *function;
    void *buffer;
    s32 unkC;
    void *cancel;
    void *cancel_buffer;
    u8 pad18[0x20];
    struct Server *link;
    struct Server *next;
    struct Queue *queue;
} Server;
typedef union {
    Server *p;
} ServerLink;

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

void sceSifRegisterRpc(Server *server, u32 command, void *function, void *buffer, void *cancel, void *cancel_buffer, Queue *queue) {
    Server *last;
    Server *first;

    disable();
    server->next = 0;
    server->link = 0;
    server->command = command;
    /* matching quirk: read through a union, so it stays after the stores above */
    first = ((ServerLink *) &queue->link)->p;
    server->function = function;
    server->buffer = buffer;
    server->cancel = cancel;
    server->cancel_buffer = cancel_buffer;
    server->queue = queue;
    if (first == 0) {
        queue->link = server;
    } else {
        for (last = first; last->link != 0; last = last->link) {
        }
        last->link = server;
    }
    __asm__ volatile("ei");
}

Server *sceSifRemoveRpc(Server *server, Queue *queue) {
    Server *next = queue->link;
    Server *cur;
    Server *at;

    disable();
    at = next;
    if (next == server) {
        queue->link = at->link;
    } else {
        while (at != 0) {
            Server *link = at->link;

            next = link;
            cur = next;
            if (link == server) {
                at->link = server->link;
                break;
            }
            at = cur;
        }
    }
    __asm__ volatile("ei");
    return at;
}
