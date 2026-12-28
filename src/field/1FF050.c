#include "common.h"
#include "slots.h"

extern s32 D_0024730C;
extern s32 FieldHeapAlloc();
extern s32 D_00239504;
extern s32 D_0023950C;
extern s32 D_00239510;
extern s32 D_00239514;
extern s32 D_00239590;
extern s32 D_0023959C;
extern s32 gFieldMap;

s32 func_001FF050(void) {
    return D_0024730C;
}

void func_001FF060(void) {
    if (D_00239514 == 0) {
        D_00239510 = 1;
        D_0023950C = 0xFFFF;
        D_00239514 = FieldHeapAlloc(0x100000);
    }
    if (D_00239590 > 0) {
        (*((s32 (**)(s32, s32, u32)) func_0025A348Slot))(D_00239514, D_00239504, ((u32) (((((s32) (D_00239590 - 1)) >> 0xB) + 1) << 0xB)) >> 5);
        D_0023959C = D_00239590;
        D_00239510 |= 1;
        D_0023950C = gFieldMap;
    }
}
