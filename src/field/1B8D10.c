#include "common.h"
#include "field_draw.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} SaveTotals;

typedef struct {
    MenuWindow window[2];
} Windows;

typedef struct {
    NJS_TEXANIM anim[3];
} Anims;

extern Windows gMenuTotalsWindowPlaces;
extern Anims gMenuTotalsAnims;
extern SaveTotals *gSaveData;
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuHeadingTexList;
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern void MenuDrawWindow(MenuWindow *window, s32 style);

/* the party's window of one screen: the figures, three totals and the frame */
void MenuDrawTotalsWindow(s32 which) {
    NJS_SPRITE sprite;
    Windows windows = gMenuTotalsWindowPlaces;
    SaveTotals *save = gSaveData;
    Anims anims = gMenuTotalsAnims;
    s32 i;

    sprite.tanim = anims.anim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    for (i = 0; i < 3; i++) {
        sprite.tanim = anims.anim;
        sprite.p.x = windows.window[which].x;
        sprite.tlist = &gMenuHeadingTexList;
        sprite.p.y = windows.window[which].y + i * 24.0f;
        DrawSprite2D(&sprite, i, -16.0f, 0x22);
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuDigitAnim;
        sprite.p.x = windows.window[which].x + 216.0f - 6.0f;
        DrawSprite2D(&sprite, i + 22, -16.0f, 0x22);
    }
    sprite.tanim = gMenuDigitAnim;
    sprite.p.x = windows.window[which].x + 144.0f + 6.0f;
    sprite.p.y = windows.window[which].y;
    MenuDrawNumber(save->unk8, &sprite, -16.0f, 1, 5);
    sprite.p.x = windows.window[which].x + 144.0f + 6.0f;
    sprite.p.y += 24.0f;
    MenuDrawNumber(save->unkC, &sprite, -16.0f, 1, 5);
    sprite.p.x = windows.window[which].x + 120.0f + 6.0f;
    sprite.p.y += 24.0f;
    MenuDrawNumber(save->unk4, &sprite, -16.0f, 1, 7);
    MenuDrawWindow(&windows.window[which], 0);
}
