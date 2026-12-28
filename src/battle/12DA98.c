#include "common.h"

extern u32 __fixunssfsi(f32);

typedef struct {
    f32 width;
    f32 height;
    s32 unk8;
    s32 unkC;
    s32 unk10[4];
} Sprite0012DA98;

typedef struct {
    f32 size;
    f32 x, y, z;
    f32 rise;               /* +0x10 */
} Mote0012DA98;

typedef struct {
    u8 pad0[0xC];
    Mote0012DA98 *mote;
} Cloud0012DA98;

typedef struct {
    s32 id;
    u8 pad4[8];
    f32 fade;               /* +0xC */
} Unit0012DA98;

extern Cloud0012DA98 D_0016E9D8[];
extern u8 D_00161AC0[];
extern u8 D_00167E68[];
extern void func_001191E8(Sprite0012DA98 *, void *, f32, f32, f32, f32);

/* Draws the thirty-two motes rising around a unit. */
void func_0012DA98(Unit0012DA98 *unit) {
    Sprite0012DA98 sprite;
    Mote0012DA98 *mote;
    Cloud0012DA98 *cloud;
    s32 i;

    cloud = &D_0016E9D8[unit->id];
    (*(void (**)(void))0x10066C)();
    (*(void (**)(s32, s32))0x100588)(0, 8);
    (*(void (**)(s32, s32))0x100588)(1, 10);
    (*(s32 (**)(void *))0x100A14)(D_00161AC0);
    (*(void (**)(s32))0x100884)(1);
    (*(void (**)(s32, u32))0x1009F4)(7, (__fixunssfsi(unit->fade * 4278190080.0f) & 0xFF000000) | 0xFFFFFF);
    mote = cloud->mote;
    sprite.unk8 = 0;
    sprite.unkC = 0;
    for (i = 31; i >= 0; i--, mote++) {
        if (mote->size <= 0.0f) {
            continue;
        }
            if (mote->rise > 120.0f) {
                sprite.width = sprite.height = mote->size * (320.0f - mote->rise) * 0.005f;
            } else {
                sprite.width = sprite.height = mote->size;
            }
            func_001191E8(&sprite, D_00167E68, mote->x, mote->y + mote->rise, mote->z, 0.0f);
    }
    (*(void (**)(void))0x100880)();
    (*(void (**)(s32, s32))0x100588)(0, 8);
    (*(void (**)(s32, s32))0x100588)(1, 6);
    (*(void (**)(void))0x100670)();
}
