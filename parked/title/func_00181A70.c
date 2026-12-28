// Parked: score 28.
#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u8 unk0[8];
    f32 x;
    f32 top;
    f32 bottom;
} Mode;

extern Mode D_0018CFA8[];
extern s32 D_00187C10;

void func_00181A70(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr) {
    NJS_SPRITE copy = *sprite;

    copy.p.x *= D_0018CFA8[D_00187C10].x;
    copy.sx *= D_0018CFA8[D_00187C10].x;
    copy.sy *= D_0018CFA8[D_00187C10].bottom;
    copy.p.y *= D_0018CFA8[D_00187C10].bottom;
    (*(s32 (**)(NJS_SPRITE *, s32, f32, u32))njDrawSprite2DSlot)(&copy, n, pri, attr);
}
