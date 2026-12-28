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

extern Windows D_00240CF8;
extern Anims D_00240D30;
extern SaveTotals *gSaveData;
extern NJS_TEXANIM D_002410E0[];
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuHeadingTexList;
extern void func_001BE7E0(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern void func_001BF0A0(MenuWindow *window, s32 style);

/* the party's window of one screen: the figures, three totals and the frame */
void func_001B8D10(s32 which) {
    NJS_SPRITE sprite;
    Windows windows = D_00240CF8;
    SaveTotals *save = gSaveData;
    Anims anims = D_00240D30;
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
        sprite.tanim = D_002410E0;
        sprite.p.x = windows.window[which].x + 216.0f - 6.0f;
        DrawSprite2D(&sprite, i + 22, -16.0f, 0x22);
    }
    sprite.tanim = D_002410E0;
    sprite.p.x = windows.window[which].x + 144.0f + 6.0f;
    sprite.p.y = windows.window[which].y;
    func_001BE7E0(save->unk8, &sprite, -16.0f, 1, 5);
    sprite.p.x = windows.window[which].x + 144.0f + 6.0f;
    sprite.p.y += 24.0f;
    func_001BE7E0(save->unkC, &sprite, -16.0f, 1, 5);
    sprite.p.x = windows.window[which].x + 120.0f + 6.0f;
    sprite.p.y += 24.0f;
    func_001BE7E0(save->unk4, &sprite, -16.0f, 1, 7);
    func_001BF0A0(&windows.window[which], 0);
}
