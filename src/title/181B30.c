#include "common.h"
#include "slots.h"

typedef struct {
    f32 x;
    f32 y;
} Point;

typedef struct {
    u8 unk0[8];
    f32 x;
    f32 top;
    f32 bottom;
} Mode;

extern Mode D_0018CFA8[];
extern s32 D_00187C10;

void func_00181B30(s32 arg0, s32 arg1, Point *point) {
    (*(void (**)(void))njProjectScreenSlot)();
    {
        f32 x = point->x;
        f32 y = point->y;

        x /= D_0018CFA8[D_00187C10].x;
        y /= D_0018CFA8[D_00187C10].bottom;
        point->x = x;
        point->y = y;
    }
}
