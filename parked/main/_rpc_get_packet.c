/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
/* score 120: the disc loads the reset id (one) again after advancing the counter past zero. */
#include "common.h"

#pragma nosched
typedef struct  {
    u8 pad0[0x10];
    s32 rec_id;
    void *paddr;
    s32 pid;
    u8 pad1C[0x24];
} Packet;
typedef struct  {
    s32 pid;
    Packet *table;
    s32 count;
} PacketData;

inline static void disable(void) {
    u32 status;
    do {
        asm volatile("di");
        asm volatile("sync.p");
        asm volatile("mfc0 %0, $12" : "=r"(status));
    }
    while (status & 0x10000);
}

void *_rpc_get_packet(PacketData *data) {
    s32 i;
    s32 pid;
    Packet *packet;
    Packet *table;
    s32 count;
    table = data->table;
    count = data->count;
    disable();
    do {
        packet = table;
    }
    while (0);
    for (i = 0; i < count; i++, packet++) {
        if (!(packet->rec_id & 1)) {
            packet->rec_id = (i << 16) | 5;
            pid = ++data->pid;
            if (pid == 1) {
                data->pid++;
                pid = 1;
            }
            packet->pid = pid;
            packet->paddr = packet;
            asm volatile("ei");
            return packet;
        }
    }
    asm volatile("ei");
    return 0;
}
