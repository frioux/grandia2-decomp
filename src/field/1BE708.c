#include "common.h"
#include "field_draw.h"

typedef struct {
    s32 value;
    s32 unk4;
    s32 unk8;
    f32 pri;
    s32 unk10;
    s32 wide;
    s32 unk18;
} Number;
extern NJS_TEXANIM gMenuDigitAnim[];
extern void MenuDrawNumberEx(NJS_SPRITE *sprite, Number *number);

s32 SplitDigits(s32 value, u8 *digits) {
    s32 three;
    s32 small;
    s32 rest = value;

    digits[3] = 0;
    digits[2] = 0;
    digits[1] = 0;
    digits[0] = 0;
    if (value >= 1000) {
        do {
            digits[0]++;
            rest -= 1000;
        } while (rest >= 1000);
    }
    while (rest >= 100) {
        digits[1]++;
        rest -= 100;
    }
    while (rest >= 10) {
        digits[2]++;
        rest -= 10;
    }
    digits[3] = rest;
    if (value >= 1000) {
        return 0;
    }
    if (value >= 100) {
        return 1;
    }
    small = value < 10;
    three = 3;
    if (small) {
        return three;
    }
    return 2;
}

void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, s32 arg2, u8 arg3, f32 pri) {
    Number number;

    number.value = value;
    number.unk4 = arg3;
    number.unk8 = arg2;
    number.pri = pri;
    number.unk10 = 0;
    number.wide = 0;
    if (sprite->tanim != gMenuDigitAnim) {
        number.wide = 1;
    }
    number.unk18 = 0;
    MenuDrawNumberEx(sprite, &number);
}
