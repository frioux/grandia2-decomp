/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 410 */
/* volatile in delay slots */
#include "common.h"

static inline void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

typedef struct Server {
    s32 command;
    void *func;
    void *buffer;
    s32 unkC;
    void *cancel;
    void *cancel_buffer;
    u8 pad18[0x20];
    struct Server *next;
    struct Server *link;
    struct Owner *owner;
} Server;

typedef struct Owner {
    s32 thread;
    s32 active;
    Server *head;
} Owner;

void sceSifRegisterRpc(Server *server, s32 command, void *func, void *buffer, void *cancel, void *cancel_buffer, Owner *owner) {
    Server *p;

    disable();
    server->link = 0;
    server->next = 0;
    server->command = command;
    server->func = func;
    server->buffer = buffer;
    server->cancel = cancel;
    server->cancel_buffer = cancel_buffer;
    server->owner = owner;
    if (owner->head == 0) {
        owner->head = server;
    } else {
        for (p = owner->head; p->next != 0; p = p->next) {
        }
        p->next = server;
    }
    __asm__ volatile("ei");
}
