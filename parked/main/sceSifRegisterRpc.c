/* score 290: the queue head is read later and the delay slot after it is found empty. */
/* volatile in delay slots */
#include "common.h"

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
typedef struct Queue {
    s32 unk0;
    s32 unk4;
    Server *volatile first;
} Queue;

inline static void disable(void) {
    u32 status;
    do {
        asm volatile("di");
        asm volatile("sync.p");
        asm volatile("mfc0 %0, $12" : "=r"(status));
    }
    while (status & 0x10000);
}

void sceSifRegisterRpc(Server *server, u32 command, void *function, void *buffer, void *cancel, void *cancel_buffer, Queue *queue) {
    Server *last;
    Server *temp_new;
    disable();
    server->next = 0;
    server->link = 0;
    server->cancel = cancel;
    server->cancel_buffer = cancel_buffer;
    server->command = command;
    server->function = function;
    server->buffer = buffer;
    server->queue = queue;
    temp_new = queue->first;
    if (temp_new == 0) {
        queue->first = server;
    } else {
        last = temp_new;
        while (last->link != 0) {
            last = last->link;
        }
        last->link = server;
    }
    asm volatile("ei");
}
