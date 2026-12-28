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
extern NJS_TEXANIM D_002410E0[];
extern void func_001BE838(NJS_SPRITE *sprite, Number *number);

s32 func_00180B08(s32 value, u8 *digits) {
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
