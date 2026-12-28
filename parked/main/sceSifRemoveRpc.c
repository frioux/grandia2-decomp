/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 150 */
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
    u8 pad0[0x38];
    struct Server *next;
} Server;

typedef struct {
    u8 pad0[8];
    Server *head;
} Owner;

Server *sceSifRemoveRpc(Server *server, Owner *owner) {
    Server *p;

    disable();
    p = owner->head;
    if (p == server) {
        owner->head = p->next;
    } else {
        while (p != 0) {
            if (p->next == server) {
                p->next = server->next;
                break;
            }
            p = p->next;
        }
    }
    __asm__ volatile("ei");
    return p;
}
