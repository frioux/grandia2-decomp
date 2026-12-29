/* score 1500: the order of the stores and the frame, which has two more saved registers. */
#include "common.h"

typedef union {
    u64 d[2];
    u32 w[4];
} GsPacked;
extern GsPacked thPacketBuffer[];
extern u16 D_0084598C;
extern u16 D_0084598E;
extern u16 D_00845990;
extern u16 D_00845992;
extern void vifDirectSend();

void thSetScissor(u16 x0, u16 x1, u16 y0, u16 y1) {
    GsPacked *packet = thPacketBuffer;
    GsPacked *rect = packet + 1;
    s32 top = y0 - 0x10;
    s32 bottom = y1 - 0x10;
    u32 left = x0;
    u32 right = x1;

    if (top < 0) {
        top = 0;
    }
    if (bottom < 0) {
        bottom = 0;
    }
    if (left >= 0x280) {
        left = 0x27F;
    }
    if (top >= 0x1C0) {
        top = 0x1BF;
    }
    if (bottom >= 0x1C0) {
        bottom = 0x1BF;
    }
    if (right >= 0x280) {
        right = 0x27F;
    }
    packet[0].d[0] = 0x1000000000008001;
    packet[0].d[1] = 0xE;
    rect->w[1] = (bottom << 16) | top;
    rect->w[0] = (right << 16) | left;
    rect->d[1] = 0x40;
    D_0084598E = y0;
    D_0084598C = x0;
    D_00845992 = y1;
    D_00845990 = x1;
    vifDirectSend(packet, 2);
}
