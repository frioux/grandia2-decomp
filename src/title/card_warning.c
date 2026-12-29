/* The warning about the memory card shown before the title menu. */
#include "common.h"
#include "slots.h"
#include "title_menu.h"

extern NJS_TEXNAME titleTextTexNames[];
extern struct NJS_TEXLIST titleTextTexList;
extern NJS_TEXINFO titleTextTexInfos[];
extern s32 titleTextWork;
extern char *gTitleCardWarningLines[]; /* two warnings of four lines, and a fifth line */
extern NJS_TEXANIM gCardWarningAnimInit;         /* one line */
extern s32 TitleLoadTexture();
extern void TextDrawSjisProportional();
extern s32 TextFill();
extern void DrawSprite2D(NJS_SPRITE *, s32, f32, u32);

/* renders warning `which` into the five line textures */
void TitleSetupCardWarning(s32 which) {
    s32 i;

    TextFill(titleTextWork, 0xFFFF, 0x8000);
    for (i = 0; i < 5; i++) {
        titleSetTextureInfo(&titleTextTexInfos[i], titleTextWork, MENU_TEXFMT, 0x400, 0x20);
        titleSetTextureName(&titleTextTexNames[i], &titleTextTexInfos[i], 0x8C000000 + i, TEXATTR_MEMORY);
    }
    titleTextTexList.textures = titleTextTexNames;
    titleTextTexList.nbTexture = 5;
    TitleLoadTexture(&titleTextTexList);
    TextDrawSjisProportional(gTitleCardWarningLines[which * 4], &titleTextTexList, 0, 0x400);
    TextDrawSjisProportional(gTitleCardWarningLines[which * 4 + 1], &titleTextTexList, 1, 0x400);
    TextDrawSjisProportional(gTitleCardWarningLines[which * 4 + 2], &titleTextTexList, 2, 0x400);
    TextDrawSjisProportional(gTitleCardWarningLines[which * 4 + 3], &titleTextTexList, 3, 0x400);
    TextDrawSjisProportional(gTitleCardWarningLines[8], &titleTextTexList, 4, 0x400);
}

void TitleDrawCardWarning(void) {
    NJS_SPRITE sprite;
    NJS_TEXANIM anim = gCardWarningAnimInit;
    s32 i;

    (*(void (**)(NJS_TEXLIST *))njSetTextureSlot)(&titleTextTexList);
    sprite.ang = 0;
    sprite.tlist = &titleTextTexList;
    sprite.tanim = &anim;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0;
    for (i = 0; i < 4; i++) {
        anim.texid = i;
        sprite.p.x = 68.0f;
        sprite.p.y = 0x80 + i * 0x18;
        DrawSprite2D(&sprite, 0, -16.0f, 0x20);
    }
    anim.texid = 4;
    sprite.p.x = 200.0f;
    sprite.p.y = 248.0f;
    DrawSprite2D(&sprite, 0, -16.0f, 0x20);
}
