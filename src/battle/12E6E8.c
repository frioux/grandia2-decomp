#include "common.h"

typedef struct {
    s32 id;                 /* +0x0 */
    u8 pad4[8];
    f32 alpha;              /* +0xC */
    u8 pad10[0x60];
    f32 size;               /* +0x70 */
} Unit0012E6E8;

typedef struct {
    f32 alpha;              /* +0x0 */
    f32 burst;              /* +0x4 */
    f32 time[2];            /* +0x8 */
    s32 texture[2];         /* +0x10 */
    s32 angle[2];           /* +0x18 */
} Mark0012E6E8;

/* func_001191E8's sprite */
typedef struct {
    f32 width, height;
    s32 angle;
    s32 flags;
    u8 pad10[0x10];
} Sprite0012E6E8;

extern Mark0012E6E8 D_16F0F8[];
extern s32 D_00161AC0;
extern s32 D_00167E48;
extern u32 __fixunssfsi(f32);
extern f32 *UnitPartPosition(s32, s32);
extern void func_001191E8(Sprite0012E6E8 *, void *, f32, f32, f32, f32);

#define BLEND(a, b) (*(void (**)(s32, s32)) 0x100588)(a, b)
#define TEXTURE(n, a) (*(void (**)(s32, u32)) 0x1009F4)(n, a)
#define ALPHA(a) ((__fixunssfsi(a) & 0xFF000000) | 0xFFFFFF)

void func_0012E6E8(Unit0012E6E8 *unit) {
    Mark0012E6E8 *mark = &D_16F0F8[unit->id];
    Sprite0012E6E8 sprite;
    Sprite0012E6E8 flash;
    f32 *pos;
    f32 *at;
    s32 i;

    if (mark->alpha <= 0.0f) {
        return;
    }
    BLEND(0, 8);
    BLEND(1, 0xA);
    (*(void (**)(void)) 0x10066C)();
    (*(void (**)(s32 *)) 0x100A14)(&D_00161AC0);
    (*(void (**)(s32)) 0x100884)(1);
    TEXTURE(0, 0);
    pos = UnitPartPosition(unit->id, 1);
    sprite.flags = 4;
    sprite.width = sprite.height = unit->size * 0.01f;
    for (i = 0; i < 2; i++) {
        if (mark->time[i] > 0.0f) {
            sprite.angle = mark->angle[i];
            if (mark->time[i] >= 1.0f) {
                TEXTURE(mark->texture[i] + 0xF, ALPHA(unit->alpha * 4278190080.0f * mark->alpha));
            } else {
                TEXTURE(mark->texture[i] + 0xF, ALPHA(unit->alpha * 4278190080.0f * mark->alpha * mark->time[i]));
            }
            func_001191E8(&sprite, &D_00167E48, pos[0], pos[1], pos[2], 0.29585797f);
        }
    }
    (*(void (**)(void)) 0x100880)();
    BLEND(0, 8);
    BLEND(1, 6);
    (*(void (**)(void)) 0x100670)();
    if (mark->burst > 0.0f) {
        at = UnitPartPosition(unit->id, 1);
        (*(void (**)(s32)) 0x100884)(1);
        flash.flags = 4;
        flash.angle = 0;
        if (mark->burst > 1.5f) {
            flash.width = flash.height = unit->size * 0.01f + (*(f32 (**)(s32)) 0x100A44)((s32) ((mark->burst - 1.5f) * 16384.0f));
            TEXTURE(0xE, ALPHA(unit->alpha * 4278190080.0f * mark->alpha * (2.5f - mark->burst)));
        } else if (mark->burst >= 1.0f) {
            flash.width = flash.height = unit->size * 0.01f;
            TEXTURE(0xE, ALPHA(unit->alpha * 4278190080.0f * mark->alpha));
        } else {
            flash.width = flash.height = unit->size * 0.01f + (1.0f - mark->burst) * 0.5f;
            TEXTURE(0xE, ALPHA(unit->alpha * 4278190080.0f * mark->alpha * mark->burst));
        }
        func_001191E8(&flash, &D_00167E48, at[0], at[1], at[2], 0.29411763f);
        (*(void (**)(void)) 0x100880)();
    }
}
