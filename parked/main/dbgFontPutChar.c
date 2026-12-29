/* score 1560: the constants are kept in other registers and the stores come in another order. */
#include "common.h"
/* G: 8 */

extern s32 dbgScreenWidth;
extern s32 dbgScreenHeight;

u32 *dbgFontPutChar(u32 *packet, s32 x, s32 y, s32 width, s32 height, u8 ch) {
    s32 c = (ch >= 0x7B) ? (ch - 0x3A) : (ch - 0x20);
    s32 h = dbgScreenHeight;
    s32 w = dbgScreenWidth;
    s32 row = c / 32;
    u16 col = c - (row * 32);
    s32 x0 = (x + 0x800) - (w >> 1);
    s32 y0 = ((y >> 1) + 0x800) - (h >> 1);
    u16 temp_new;
    if (h == 0x1C0) {
        height >>= 1;
    }
    temp_new = (col << 6) + 0x40;
    *((u64 *) packet) = 0x60AB400000000001UL;
    *((u64 *) (packet + 2)) = 0x413413;
    packet[4] = col << 6;
    packet[5] = row << 7;
    packet[6] = 0;
    packet[7] = 0;
    packet[8] = 0xFF;
    packet[10] = 0x20;
    packet[14] = 0xFFFFFF;
    packet[9] = 0x40;
    packet[17] = (row << 7) + 0x80;
    packet[12] = x0 << 4;
    packet[13] = y0 << 4;
    packet[11] = 0x80;
    packet[15] = 0;
    packet[16] = temp_new;
    packet[18] = 0;
    packet[19] = 0;
    packet[20] = 0xFF;
    packet[26] = 0xFFFFFF;
    packet[21] = 0xFF;
    packet[22] = 0xFF;
    packet[23] = 0x80;
    packet[24] = (x0 + width) << 4;
    packet[25] = (y0 + height) << 4;
    packet[27] = 0;
    return packet + 28;
}
