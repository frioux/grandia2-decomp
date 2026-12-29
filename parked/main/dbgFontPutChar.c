/* score 1560 */
#include "common.h"
/* G: 8 */

extern s32 dbgScreenWidth;
extern s32 dbgScreenHeight;

u32 *dbgFontPutChar(u32 *packet, s32 x, s32 y, s32 width, s32 height, u8 ch) {
    s32 c = (ch >= 0x7B) ? (ch - 0x3A) : (ch - 0x20);
    s32 row;
    s32 col;
    s32 x0;
    s32 y0;
    s32 h;
    x0 = x + (0x800 - (dbgScreenWidth >> 1));
    y0 = (y >> 1) + (0x800 - (dbgScreenHeight >> 1));
    h = (dbgScreenHeight == 0x1C0) ? height >> 1 : height;
    row = c / 32;
    col = c - (row * 32);
    *((u64 *) packet) = 0x60AB400000000001UL;
    *((u64 *) (packet + 2)) = 0x413413;
    packet[4] = col << 6;
    packet[5] = row << 7;
    packet[6] = 0;
    packet[7] = 0;
    packet[8] = 0xFF;
    packet[9] = 0x40;
    packet[10] = 0x20;
    packet[11] = 0x80;
    packet[12] = x0 << 4;
    packet[13] = y0 << 4;
    packet[14] = 0xFFFFFF;
    packet[15] = 0;
    packet[16] = (col * 4 + 4) << 4;
    packet[17] = (row * 8 + 8) << 4;
    packet[18] = 0;
    packet[19] = 0;
    packet[20] = 0xFF;
    packet[21] = 0xFF;
    packet[22] = 0xFF;
    packet[23] = 0x80;
    packet[24] = (x0 + width) << 4;
    packet[25] = (y0 + h) << 4;
    packet[26] = 0xFFFFFF;
    packet[27] = 0;
    return packet + 28;
}
