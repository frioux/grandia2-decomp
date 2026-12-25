#include "common.h"
#include "battle.h"

typedef struct {
    s32 unk0;
    f32 unk4;
    s32 unk8[6];
} Rec20;
extern Rec20 D_0016F0F8[];

void func_0012E4A0(s32 *p) {
    Rec20 *r = (Rec20 *)(*p * sizeof(Rec20) + (s32)D_0016F0F8);

    r->unk4 = 1.5f;
}
