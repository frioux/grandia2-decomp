/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 335 */
#pragma nosched
#include "common.h"

typedef struct {
    u8 pad0[0x10];
    s32 rec_id;
    void *paddr;
    s32 pid;
    u8 pad1C[0x24];
} Packet;

typedef struct {
    s32 pid;
    Packet *table;
    s32 count;
} PacketData;

static inline void disable(void) {
    u32 status;

    do {
        __asm__ volatile("di");
        __asm__ volatile("sync.p");
        __asm__ volatile("mfc0 %0, $12" : "=r"(status));
    } while (status & 0x10000);
}

void *_rpc_get_packet(PacketData *data) {
    s32 i, pid;
    Packet *packet;
    s32 count;

    packet = data->table;
    count = data->count;
    disable();
    for (i = 0; i < count; i++, packet++) {
        if (!(packet->rec_id & 1)) {
            packet->rec_id = (i << 16) | 5;
            pid = ++data->pid;
            if (pid == 1) {
                data->pid++;
            }
            packet->pid = pid;
            packet->paddr = packet;
            __asm__ volatile("ei");
            return packet;
        }
    }
    __asm__ volatile("ei");
    return 0;
}
