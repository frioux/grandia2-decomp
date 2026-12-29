#include "common.h"

extern u8 *gScriptVars;

s32 EvtFlagSetByType(s16 type, s16 id, s32 on) {
    s32 idx = id >> 3;
    s32 bit = (u16)id & 7;
    u8 *p;
    u8 m;

    switch (type) {
    case 0:
        p = &gScriptVars[idx + 0x80];
        break;
    case 1:
        p = &gScriptVars[idx + 0x100];
        break;
    case 2:
        p = &gScriptVars[idx + 0x140];
        break;
    case 3:
        p = &gScriptVars[idx + 0x150];
        break;
    case 4:
        p = &gScriptVars[idx + 0x1F0];
        break;
    case 5:
        p = &gScriptVars[idx + 0x210];
        break;
    case 6:
        p = &gScriptVars[idx + 0x218];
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
    m = 1 << bit;
    if (on == 0) {
        *p &= ~m;
    } else {
        *p |= m;
    }
    return 1;
}
