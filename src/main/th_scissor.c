/* The renderer: the GS scissor rectangle. */
#include "th_render.h"

extern ThQword thPacketBuffer[];
extern u16 thScissorX0;
extern u16 thScissorY0;
extern u16 thScissorX1;
extern u16 thScissorY1;
extern void vifDirectSend(ThQword *, s32);

/* Keep the rectangle as it was asked for, and send it to the GS moved up 16
 * lines and clamped to the 640 by 448 frame buffer. */
void thSetScissor(u16 x0, u16 x1, u16 y0, u16 y1) {
    u32 left;
    u32 right;
    s32 top;
    s32 bottom;
    ThQword *scissor;

    thScissorX0 = x0;
    thScissorX1 = x1;
    thScissorY0 = y0;
    thScissorY1 = y1;
    left = x0;
    right = x1;
    top = y0 - 16;
    bottom = y1 - 16;
    if (top < 0) {
        top = 0;
    }
    if (top >= 448) {
        top = 447;
    }
    if (bottom < 0) {
        bottom = 0;
    }
    if (bottom >= 448) {
        bottom = 447;
    }
    if (left >= 640) {
        left = 639;
    }
    if (right >= 640) {
        right = 639;
    }
    thPacketBuffer[0].d[0] = 0x1000000000008001UL;
    thPacketBuffer[0].d[1] = 0xE;
    scissor = &thPacketBuffer[1];
    scissor->d[1] = 0x40;
    scissor->w[1] = (bottom << 16) | top;
    scissor->w[0] = (right << 16) | left;
    vifDirectSend(thPacketBuffer, 2);
}
