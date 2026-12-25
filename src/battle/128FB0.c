#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0xC];
} Unk16D828;

extern f32 D_0016D7F8[];
extern Unk16D828 D_0016D828[];
extern s32 D_00165CB8[];

void func_00128FB0(void) {
    s32 i;

    f32 *p = D_0016D7F8;

    for (i = 0; i < 12; i++) {
        *p++ = 66.6f;
    }
    for (i = 0; i < 12; i++) {
        D_0016D828[i].unk0 = 0;
    }
    for (i = 0; i < 12; i++) {
        D_00165CB8[i] = 0x80;
    }
}
