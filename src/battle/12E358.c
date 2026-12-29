#include "common.h"
#include "battle.h"
#include "slots.h"

typedef struct {
    s32 unit;
    s32 frame;
} Mark12E358;

extern Mark12E358 fxFailLabels[];
extern u8 btlFxTexList[];
extern u8 fxFailLabelSprites[];
extern u32 __fixunssfsi(f32);
extern f32 BtlUnitTop(s32);
extern f32 *UnitPartPosition(s32, s32);
extern void BtlSpriteDraw3d(f32 *, void *, f32, f32, f32, f32);

/* Draws the mark over a unit's head. */
void FxFailLabelDraw(BattleUnit *unit) {
    f32 colour[8];
    Mark12E358 *mark = &fxFailLabels[unit->id];
    f32 height;
    u8 *shape;

    if (mark->unit < 0 || mark->frame >= 3) {
        return;
    }
    (*(void (**)(u8 *))njSetTextureSlot)(btlFxTexList);
    njQuadTextureStart(1);
    *(s32 *)&colour[3] = 4;
    colour[2] = 0.0f;
    colour[1] = 1.0f;
    colour[0] = 1.0f;
    njSetQuadTexture(4, (__fixunssfsi(unit->unkC * 4278190080.0f) & 0xFF000000) | 0xFFFFFF);
    shape = fxFailLabelSprites + mark->frame * 0x20;
    height = BtlUnitTop(unit->id);
    height += UnitPartPosition(unit->id, 1)[1];
    BtlSpriteDraw3d(colour, shape, unit->position[0], height * 0.5f, unit->position[2], 0.29411762952804565f);
    njQuadTextureEnd();
}
