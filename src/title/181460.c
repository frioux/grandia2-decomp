#include "common.h"
#include "slots.h"

typedef struct {
    f32 v[29];
} Prim181460;

typedef struct {
    u8 unk0[8];
    f32 x;
    f32 top;
    f32 bottom;
} Mode;

extern Mode D_0018CFA8[];
extern s32 D_00187C10;

void func_00181460(Prim181460 *src) {
    Prim181460 prim = *src;
    prim.v[11] *= D_0018CFA8[D_00187C10].x;
    prim.v[13] *= D_0018CFA8[D_00187C10].x;
    prim.v[5] *= D_0018CFA8[D_00187C10].x;
    prim.v[16] *= D_0018CFA8[D_00187C10].x;
    prim.v[12] *= D_0018CFA8[D_00187C10].bottom;
    prim.v[14] *= D_0018CFA8[D_00187C10].bottom;
    prim.v[6] *= D_0018CFA8[D_00187C10].bottom;
    prim.v[17] *= D_0018CFA8[D_00187C10].bottom;
    (*(void (**)(Prim181460 *))func_00258A78Slot)(&prim);
}
