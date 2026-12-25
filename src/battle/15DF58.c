#include "common.h"
#include "battle.h"

typedef struct {
    s32 unk0;
    u8 unk4[0x1C];
    s32 unk20;
    s32 unk24;
} Unk170910;

extern Unk170910 D_00170910;
extern s32 D_00170938[12];

void func_0015DF58(void) {
    s32 i;

    D_00170910.unk0 = 0;
    D_00170910.unk20 = 0;
    D_00170910.unk24 = 0;
    for (i = 11; i >= 0; i--) {
        D_00170938[11 - i] = 0;
    }
}
