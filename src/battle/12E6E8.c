#include "common.h"
#include "slots.h"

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

/* BtlSpriteDraw3d's sprite */
typedef struct {
    f32 width, height;
    s32 angle;
    s32 flags;
    u8 pad10[0x10];
} Sprite0012E6E8;

extern Mark0012E6E8 fxStoredDamageMarks[];
extern s32 btlFxTexList;
extern s32 fxStoredDamageMarkSprite;
extern u32 __fixunssfsi(f32);
extern f32 *UnitPartPosition(s32, s32);
extern void BtlSpriteDraw3d(Sprite0012E6E8 *, void *, f32, f32, f32, f32);

#define BLEND(a, b) njColorBlendingMode(a, b)
#define TEXTURE(n, a) njSetQuadTexture(n, a)
#define ALPHA(a) ((__fixunssfsi(a) & 0xFF000000) | 0xFFFFFF)

void FxStoredDamageMarkDraw(Unit0012E6E8 *unit) {
    Mark0012E6E8 *mark = &fxStoredDamageMarks[unit->id];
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
    njFogDisable();
    (*(void (**)(s32 *)) njSetTextureSlot)(&btlFxTexList);
    njQuadTextureStart(1);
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
            BtlSpriteDraw3d(&sprite, &fxStoredDamageMarkSprite, pos[0], pos[1], pos[2], 0.29585797f);
        }
    }
    njQuadTextureEnd();
    BLEND(0, 8);
    BLEND(1, 6);
    njFogEnable();
    if (mark->burst > 0.0f) {
        at = UnitPartPosition(unit->id, 1);
        njQuadTextureStart(1);
        flash.flags = 4;
        flash.angle = 0;
        if (mark->burst > 1.5f) {
            flash.width = flash.height = unit->size * 0.01f + njSin((s32) ((mark->burst - 1.5f) * 16384.0f));
            TEXTURE(0xE, ALPHA(unit->alpha * 4278190080.0f * mark->alpha * (2.5f - mark->burst)));
        } else if (mark->burst >= 1.0f) {
            flash.width = flash.height = unit->size * 0.01f;
            TEXTURE(0xE, ALPHA(unit->alpha * 4278190080.0f * mark->alpha));
        } else {
            flash.width = flash.height = unit->size * 0.01f + (1.0f - mark->burst) * 0.5f;
            TEXTURE(0xE, ALPHA(unit->alpha * 4278190080.0f * mark->alpha * mark->burst));
        }
        BtlSpriteDraw3d(&flash, &fxStoredDamageMarkSprite, at[0], at[1], at[2], 0.29411763f);
        njQuadTextureEnd();
    }
}
