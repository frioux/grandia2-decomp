/* score about 1850: register choice for the packet and the order of the constant stores. */
#include "common.h"

typedef struct  {
    u8 unk0[0x18];
    s32 flags;
} Sprite;
extern u64 D_00820F80[];
extern void func_00273BB8(void *);
extern u64 func_0025FF88(s32);
extern void func_002610E8();

void func_002640D0(s32 *mode, Sprite *sprite, s32 half) {
    u64 *packet = D_00820F80;
    u32 *color = (u32 *) (packet + 4);
    s32 count;
    u64 blend;
    s16 temp_new;
    {
        u64 loops = (sprite->flags & 4) ? (6) : (4);
        packet[0] = (loops | (((u64) 1) << 15)) | (((u64) 1) << 60);
    }
    packet[1] = 0xE;
    packet[3] = 0x47;
    packet[2] = 0x5000D;
    packet[5] = 0x3B;
    color[1] = 0x80;
    color[0] = (half) ? (0) : (0x80);
    packet[7] = 0x1A;
    packet[6] = 1;
    do {
    }
    while (0);
    count = 4;
    if (sprite->flags & 4) {
        count = 6;
        func_00273BB8(packet + 8);
        blend = 1;
        packet[10] = 0;
        packet[11] = 0x4A;
    } else {
        blend = 0;
    }
    if ((*mode) & 0x80) {
        blend = 0;
    }
    temp_new = (*mode) & 0x100;
    if (temp_new) {
        blend = 1;
    }
    packet[(count * 2) + 1] = 0x4E;
    packet[count * 2] = (func_0025FF88(1) | (blend << 32)) | 0x3A000000;
    func_002610E8(packet, count + 1, count);
}
