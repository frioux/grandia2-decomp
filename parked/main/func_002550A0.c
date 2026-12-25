#include "common.h"

typedef struct {
    s32 unk0[7];
    s32 unk1C;
} W;
extern s32 D_0040A6CC;
extern W *D_002E6AE0;

s32 func_002550A0(void) {
    if (D_0040A6CC != 0) {
        return D_002E6AE0->unk1C;
    }
    return 0;
}
