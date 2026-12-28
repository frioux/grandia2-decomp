/* score about 2500: register allocation of the clamps and the packet addresses. */
#include "common.h"

extern u64 D_00820F80[];
extern u16 D_0084598C;
extern u16 D_0084598E;
extern u16 D_00845990;
extern u16 D_00845992;
extern void func_002610E8(void *, s32);

/* Set the scissor, keeping it on the screen. */
void func_00269A60(u16 x0, u16 x1, u16 y0, u16 y1) {
    s32 top = y0 - 0x10;
    s32 bottom = y1 - 0x10;
    u64 *packet = D_00820F80;
    u32 *rect = (u32 *) (packet + 2);
    u32 left;
    u32 right;

    top = top < 0 ? 0 : top;
    bottom = bottom < 0 ? 0 : bottom;
    left = x0 < 0x280 ? x0 : 0x27F;
    top = top < 0x1C0 ? top : 0x1BF;
    right = x1 < 0x280 ? x1 : 0x27F;
    bottom = bottom < 0x1C0 ? bottom : 0x1BF;
    packet[0] = 0x1000000000008001;
    rect[1] = top | (bottom << 16);
    D_0084598E = y0;
    D_00845992 = y1;
    D_0084598C = x0;
    D_00845990 = x1;
    packet[1] = 0xE;
    rect[0] = left | (right << 16);
    packet[3] = 0x40;
    func_002610E8(packet, 2);
}
