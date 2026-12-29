#include "common.h"
#include "battle.h"

extern s32 *btlCaption;

void BtlCaptionInit(void) {
    btlCaption = 0;
}

typedef struct {
    u8 pad0[0x1C];
    u32 top[2];
    u32 bottom[2];
} Tint141430;

typedef struct {
    s32 index;
    u8 pad4[0x11C];
    s32 *kind;
} Actor141430;

void ActionPopupSetColours(Tint141430 *arg0, Actor141430 *arg1) {
    if (arg1->index < 4) {
        switch (*arg1->kind) {
            case 1:
                arg0->top[0] = arg0->top[1] = 0xC0000010;
                arg0->bottom[0] = arg0->bottom[1] = 0x80402080;
                break;
            case 2:
                arg0->top[0] = arg0->top[1] = 0xC00C0C0C;
                arg0->bottom[0] = arg0->bottom[1] = 0x80606060;
                break;
            case 3:
                arg0->top[0] = arg0->top[1] = 0xC0200000;
                arg0->bottom[0] = arg0->bottom[1] = 0x80A03030;
                break;
            case 5:
                arg0->top[0] = arg0->top[1] = 0xC0101000;
                arg0->bottom[0] = arg0->bottom[1] = 0x80808020;
                break;
            case 6:
                arg0->top[0] = arg0->top[1] = 0xC0101000;
                arg0->bottom[0] = arg0->bottom[1] = 0x80806040;
                break;
            case 4:
            case 7:
            default:
                arg0->top[0] = arg0->top[1] = 0xC0002000;
                arg0->bottom[0] = arg0->bottom[1] = 0x8040A020;
                break;
        }
    } else {
                arg0->top[0] = arg0->top[1] = 0xE0000020;
                arg0->bottom[0] = arg0->bottom[1] = 0xA04020A0;
    }
}
