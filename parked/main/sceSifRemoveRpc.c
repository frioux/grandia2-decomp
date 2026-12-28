/* volatile in delay slots */
/* score 150: the first server is kept in another register while the list is searched. */
#include "common.h"

typedef struct Server {
    u8 pad0[0x38];
    struct Server *link;
} Server;

typedef struct {
    s32 unk0;
    s32 unk4;
    Server *first;
} Queue;

static inline void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

/* Take a server out of a queue. */
Server *sceSifRemoveRpc(Server *server, Queue *queue) {
    Server *at;

    at = queue->first;
    disable();
    if (at == server) {
        queue->first = at->link;
    } else {
        while (at != 0) {
            if (at->link == server) {
                at->link = server->link;
                break;
            }
            at = at->link;
        }
    }
    __asm__ volatile("ei");
    return at;
}
