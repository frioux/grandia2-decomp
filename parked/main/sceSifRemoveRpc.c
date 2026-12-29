/* score 90: only $3 and $6 are exchanged: next is in $3 on the disc and at in $6. */
#include "common.h"

typedef struct Server {
    u8 pad0[0x38];
    struct Server *link;
} Server;
typedef struct  {
    s32 unk0;
    s32 unk4;
    Server *first;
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

Server *sceSifRemoveRpc(Server *server, Queue *queue) {
    Server *next = queue->first;
    Server *at;

    disable();
    at = next;
    if (next == server) {
        queue->first = at->link;
    } else {
        while (at != 0) {
            Server *link = at->link;

            next = link;
            if (link == server) {
                at->link = server->link;
                break;
            }
            at = next;
        }
    }
    asm volatile("ei");
    return at;
}
