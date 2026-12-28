#include "common.h"

extern u32 __fixunssfsi(f32);

typedef struct {
    f32 width;
    f32 height;
    s32 unk8;
    s32 unkC;
    s32 unk10[4];
} Sprite0012E010;

typedef struct {
    s32 used;
    f32 alpha;
    f32 rise;
    f32 size;
} Puff0012E010;

typedef struct {
    s32 id;
    u8 pad4[8];
    f32 fade;               /* +0xC */
    u8 pad10[0x70];
    f32 x, y, z;            /* +0x80 */
} Unit0012E010;

extern f32 D_00165D70[];
extern void *D_00161AD4;
extern s32 D_00161880;
extern Puff0012E010 D_0016EAA8[][8];
extern u8 D_00168110[];
extern f32 func_00118688(s32);
extern void func_001191E8(Sprite0012E010 *, void *, f32, f32, f32, f32);

/* Draws the seven bubbles rising over a unit. */
void func_0012E010(Unit0012E010 *unit) {
    Sprite0012E010 sprite;
    Puff0012E010 *puff;
    s32 i;
    f32 top;

    if (unit->fade <= 0.0f) {
        return;
    }
    if (D_00165D70[unit->id] <= 0.0f) {
        return;
    }
        (*(void (**)(s32))0x100884)(1);
        (*(s32 (**)(void *))0x100A14)(D_00161AD4);
        (*(void (**)(s32, u32))0x1009F4)(1, 0xFFFFFFFF);
        sprite.unk8 = 0;
        sprite.unkC = 0;
        puff = D_0016EAA8[unit->id];
        top = func_00118688(unit->id);
        for (i = 1; i < 8; i++, puff++) {
            if (puff->used != 0) {
                sprite.width = sprite.height = puff->size + puff->size;
                (*(void (**)(s32, u32))0x1009F4)(1, (__fixunssfsi(puff->alpha * 4278190080.0f * unit->fade * D_00165D70[unit->id]) & 0xFF000000) | 0xFFFFFF);
                func_001191E8(&sprite, D_00168110 + i * 0x20, unit->x,
                              top + puff->rise + (*(f32 (**)(s32))0x100A44)((D_00161880 << 10) - i * 0x3000) * 8.0f,
                              unit->z, 0.0f);
            }
        }
        (*(void (**)(void))0x100880)();
}
