#include "common.h"
#include "battle.h"

typedef struct {
    s32 unk0[11];
} Rec2Cb;
extern Rec2Cb D_00164BA0[];
extern Rec2Cb *D_0016D75C;
void func_00125098(s32 i) {
    if (i < 0) {
        i = 0;
    }
    D_0016D75C = &D_00164BA0[i];
}
