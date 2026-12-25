#include "common.h"

extern s32 D_00420B00;
extern volatile s32 D_00420B10[];

void func_00260B58(void) {
    s32 i;

    while (D_00420B10[D_00420B00 ^ 1] == 2) {
        for (i = 0; i < 100 && D_00420B10[D_00420B00 ^ 1] == 2; i++) {
        }
    }
}

