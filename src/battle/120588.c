#include "common.h"
#include "battle.h"

typedef struct {
    s32 unk0;
    s32 unk4[7];
} Rec20z;
extern Rec20z D_0016D4E8[];
extern s32 D_0016D6E8;

void func_00120588(void) {
    s32 i;
    Rec20z *p = D_0016D4E8;

    for (i = 0xF; i >= 0; i--) {
        p->unk0 = 0;
        p++;
    }
    D_0016D6E8 = 0;
}
