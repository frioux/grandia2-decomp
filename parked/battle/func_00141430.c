/* Parked: score 160 (levers). */
#include "common.h"


typedef struct {
    u8 pad0[0x1C];
    u32 colorA;
    u32 colorB;
    u32 shadeA;
    u32 shadeB;
} Tint141430;

typedef struct {
    s32 index;
    u8 pad4[0x11C];
    s32 *kind;
} Actor141430;

void func_00141430(Tint141430 *arg0, Actor141430 *arg1) {
    if (arg1->index < 4) {
        switch (*arg1->kind) {
            case 1:
                arg0->colorA = 0x80402080;
                arg0->shadeA = 0xC0000010;
                arg0->colorB = 0x80402080;
                arg0->shadeB = 0xC0000010;
                break;
            case 2:
                arg0->colorA = 0x80606060;
                arg0->shadeA = 0xC00C0C0C;
                arg0->colorB = 0x80606060;
                arg0->shadeB = 0xC00C0C0C;
                break;
            case 3:
                arg0->colorA = 0x80A03030;
                arg0->shadeA = 0xC0200000;
                do {
            }
            while (0);
                arg0->colorB = 0x80A03030;
                arg0->shadeB = 0xC0200000;
                break;
            case 5:
                arg0->colorA = 0x80808020;
                arg0->shadeA = 0xC0101000;
                arg0->colorB = 0x80808020;
                arg0->shadeB = 0xC0101000;
                break;
            case 6:
                arg0->colorA = 0x80806040;
                arg0->shadeA = 0xC0101000;
                arg0->colorB = 0x80806040;
                arg0->shadeB = 0xC0101000;
                break;
            case 4:
            case 7:
            default:
                arg0->colorA = 0x8040A020;
                arg0->shadeA = 0xC0002000;
                arg0->colorB = 0x8040A020;
                arg0->shadeB = 0xC0002000;
                break;
        }
    } else {
        arg0->colorA = 0xA04020A0;
        arg0->shadeA = 0xE0000020;
        arg0->colorB = 0xA04020A0;
        arg0->shadeB = 0xE0000020;
    }
}
