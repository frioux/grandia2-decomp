#include "common.h"
#include "battle.h"

typedef struct {
    s32 unit;
    s32 frame;
} Mark12E358;

extern Mark12E358 D_16F098[];
extern u8 D_00161AC0[];
extern u8 D_00167DE8[];
extern u32 __fixunssfsi(f32);
extern f32 func_00118688(s32);
extern f32 *UnitPartPosition(s32, s32);
extern void func_001191E8(f32 *, void *, f32, f32, f32, f32);

/* Draws the mark over a unit's head. */
void func_0012E358(BattleUnit *unit) {
    f32 colour[8];
    Mark12E358 *mark = &D_16F098[unit->id];
    f32 height;
    u8 *shape;

    if (mark->unit < 0 || mark->frame >= 3) {
        return;
    }
    (*(void (**)(u8 *))0x100A14)(D_00161AC0);
    (*(void (**)(s32))0x100884)(1);
    *(s32 *)&colour[3] = 4;
    colour[2] = 0.0f;
    colour[1] = 1.0f;
    colour[0] = 1.0f;
    (*(void (**)(s32, u32))0x1009F4)(4, (__fixunssfsi(*(f32 *)&unit->pad8[4] * 4278190080.0f) & 0xFF000000) | 0xFFFFFF);
    shape = D_00167DE8 + mark->frame * 0x20;
    height = func_00118688(unit->id);
    height += UnitPartPosition(unit->id, 1)[1];
    func_001191E8(colour, shape, unit->position[0], height * 0.5f, unit->position[2], 0.29411762952804565f);
    (*(void (**)(void))0x100880)();
}
