/* score 1435: register choice for the packet and the order of the constant stores. */
#include "common.h"

typedef struct  {
    u8 unk0[0x18];
    s32 flags;
} Sprite;
extern u64 thPacketBuffer[];
extern void th_alphablend(void *);
extern u64 gsGetZbufPage();
extern void vifDirectSend();

void thEntrySendGsState(s32 *mode, Sprite *sprite, s32 half) {
    u64 *packet = thPacketBuffer;
    u32 *color = (u32 *) (packet + 4);
    s32 count;
    u64 blend;
    s16 temp_new;
    {
        u64 loops = (sprite->flags & 4) ? (6) : (4);
        packet[0] = (loops | (((u64) 1) << 15)) | (((u64) 1) << 60);
    }
    packet[1] = 0xE;
    packet[5] = 0x3B;
    packet[3] = 0x47;
    packet[2] = 0x5000D;
    packet[7] = 0x1A;
    color[0] = (half) ? (0) : (0x80);
    color[1] = 0x80;
    packet[6] = 1;
    do {
    }
    while (0);
    count = 4;
    if (sprite->flags & 4) {
        count = 6;
        th_alphablend(packet + 8);
        blend = 1;
        packet[10] = 0;
        packet[11] = 0x4A;
    } else {
        blend = 0;
    }
    temp_new = (*mode) & 0x100;
    if ((*mode) & 0x100) {
        blend = 0;
    }
    if (temp_new) {
        blend = 1;
    }
    packet[(count * 2) + 1] = 0x4E;
    packet[count * 2] = (gsGetZbufPage() | (blend << 32)) | 0x3A000000;
    vifDirectSend(packet, count + 1, count);
}
