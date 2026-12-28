/* Sony PS2 SDK library code: see THIRD_PARTY.md. */
#include "common.h"

extern s32 RemoveDmacHandler(s32, s32);
extern s32 func_002A55B8(s32);
extern s32 D_003FA73C;
extern s32 D_01149E94;

void func_002A6DF8(void) {
    func_002A55B8(5);
    RemoveDmacHandler(5, D_01149E94);
    D_003FA73C = 0;
}

typedef struct {
    s32 pad[5];
    s32 unk14;
    s32 unk18;
} S;
extern S D_01149E98;

s32 func_002A6E30(s32 a, s32 b) {
    s32 old = D_01149E98.unk14;

    D_01149E98.unk14 = a;
    D_01149E98.unk18 = b;
    return old;
}
