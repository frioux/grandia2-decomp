#include "common.h"

extern u8 *gScriptVars;

s32 EvtFlagGetByType(s16 type, s16 index) {
    u8 *flags;
    s32 byte;
    s32 bit;

    byte = index >> 3;
    bit = index & 7;
    switch (type) {
    case 0:
        flags = gScriptVars + (byte + 0x80);
        break;
    case 1:
        flags = gScriptVars + (byte + 0x100);
        break;
    case 2:
        flags = gScriptVars + (byte + 0x140);
        break;
    case 3:
        flags = gScriptVars + (byte + 0x150);
        break;
    case 4:
        flags = gScriptVars + (byte + 0x1F0);
        break;
    case 5:
        flags = gScriptVars + (byte + 0x210);
        break;
    case 6:
        flags = gScriptVars + (byte + 0x218);
        break;
    default:
        return 0;
    }
    switch (bit) {
    case 0:
        bit = 7;
        break;
    case 1:
        bit = 6;
        break;
    case 2:
        bit = 5;
        break;
    case 3:
        bit = 4;
        break;
    case 4:
        bit = 3;
        break;
    case 5:
        bit = 2;
        break;
    case 6:
        bit = 1;
        break;
    case 7:
        bit = 0;
        break;
    }
    return (*flags >> bit) & 1;
}
