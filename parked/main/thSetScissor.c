/* score 1375 (224 bytes, disc 240): the disc saves four registers (s0-s3), ours two; the
 * extra ones hold the %hi of thPacketBuffer and of the scissor globals and the address
 * of the second quadword, so the disc keeps more values live at once. Ruled out, all
 * 1395 or worse: statement orders, one packet pointer or indexed access, helpers taking
 * and returning a pointer or an s32 *, the whole packet in one inline helper, building
 * the second quadword as a single u64. Writing the quadwords through two inline helpers
 * that return the next index, with the globals stored early, is the closest so far;
 * clipTop is permuter residue. Also tried the th_packet.c style (PUT and
 * thPacketBuffer[n++] on a Qword): 1955 at best with
 * levers, 1415 after 6 minutes of permuter, nosched far worse. */
#include "common.h"

typedef union {
    u64 d[2];
    u32 w[4];
} GsPacked;
extern GsPacked thPacketBuffer[];
extern u16 thScissorX0;
extern u16 thScissorY0;
extern u16 thScissorX1;
extern u16 thScissorY1;
extern void vifDirectSend();

static inline s32 put(s32 n, u64 value, u64 reg) {
    GsPacked *p = &thPacketBuffer[n];
    p->d[0] = value;
    p->d[1] = reg;
    return n + 1;
}

static inline s32 put2(s32 n, u32 x0, u32 x1, u32 y0, u32 y1, u64 reg) {
    u32 *p = (u32 *)&thPacketBuffer[n];
    p[0] = (x1 << 16) | x0;
    p[1] = (y1 << 16) | y0;
    *(u64 *)&p[2] = reg;
    return n + 1;
}

void thSetScissor(u16 x0, u16 x1, u16 y0, u16 y1) {
    s32 clipTop;
    s32 top = y0 - 0x10;
    s32 bottom = y1 - 0x10;
    u32 left = x0;
    u32 right = x1;
    s32 n = 0;

    thScissorY1 = y1;
    thScissorY0 = y0;
    thScissorX1 = x1;
    if (top < 0) {
        top = 0;
    }
    clipTop = top >= 0x1C0;
    if (bottom < 0) {
        bottom = 0;
    }
    if (left >= 0x280) {
        left = 0x27F;
    }
    if (clipTop) {
        top = 0x1BF;
    }
    if (bottom >= 0x1C0) {
        bottom = 0x1BF;
    }
    if (right >= 0x280) {
        right = 0x27F;
    }
    thScissorX0 = x0;
    n = put(n, 0x1000000000008001, 0xE);
    n = put2(n, left, right, top, bottom, 0x40);
    vifDirectSend(thPacketBuffer, n);
}
