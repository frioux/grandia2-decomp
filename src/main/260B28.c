#include "common.h"

extern void func_00260428();
extern s32 D_00820B88;
extern s32 gsPacketPtr;

void func_00260B28(void) {
    func_00260428();
    D_00820B88 = gsPacketPtr;
}

extern volatile s32 D_00420B00;
extern volatile s32 D_00420B10[];

void func_00260B58(void) {
    s32 i;

    while (D_00420B10[D_00420B00 ^ 1] == 2) {
        for (i = 0; i < 100 && D_00420B10[D_00420B00 ^ 1] == 2; i++) {
        }
    }
}
