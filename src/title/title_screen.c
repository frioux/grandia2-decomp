/* The title screen: the press-start prompt, the menu and the debug menu. */
#include "common.h"
#include "field_draw.h"
#include "field_pad.h"
#include "slots.h"
#include "sys_vars.h"
#include "card.h"
#include "title_menu.h"
#include "programs.h"

typedef struct {
    f32 a, r, g, b;
} Argb;

extern struct NJS_TEXLIST titleScreenTexList;
extern NJS_TEXANIM gTitleTexAnims[];
extern s32 gPromptAngle; /* angle in degrees, for the pulse */
extern u16 gMarkerTimer; /* animation timer */
extern Pad *titlePad;
extern u32 gTitleCardFlags;
extern s32 gTitleCursor;
extern s8 gTitleFading;
extern s32 gTitleResult;
extern s32 gTitleDebugMenu;
extern u8 gTitleState;
extern s32 gTitleDebugColor;
extern s32 gTitleDebugSelectColor;
extern u32 gTitleDebugNumber;
extern s32 *gTitleSaveData;
extern char gTitleDebugItem0Text[];
extern char gTitleDebugItem1Text[];
extern char gTitleDebugItem2Format[];
extern char gTitleDebugItem3Text[];
extern s32 SoundPlayEffect(s16 sound);
extern CardPort *CardGetPort(s32 port);
extern void CardCheckPorts(s32 port, u32 *flags);
extern s32 FadeBegin(s32 mode);
void TitleDrawMarkers(NJS_SPRITE *sprite);


#define SetColor (*(void (**)(s32))njPrintColorSlot)
#define Print (*(void (**)(s32, char *))njPrintCSlot)
#define Format (*(void (**)(char *, char *, s32))sprintfSlot)

/* waits for start; rechecks a memory card that has changed */
void TitlePressStartUpdate(void) {
    s32 i;

    if (titlePad->pressed & PAD_START) {
        SoundPlayEffect(2);
        for (i = 0; i < 2; i++) {
            s32 id = CardGetPort(i)->ready;

            if ((gTitleCardFlags & (1 << i)) >> i != id) {
                CardCheckPorts(i, &gTitleCardFlags);
                break;
            }
        }
        gTitleState = TITLE_MENU;
        gTitleCursor = 1;
    }
}

/* the pulsing prompt below the title, unless bit 0 of the word at 0x104018 hides it */
void TitleDrawPrompt(void) {
    if (!(sysDemoMode & 1)) {
        Argb color;
        NJS_SPRITE sprite;

        sprite.ang = 0;
        sprite.tlist = &titleScreenTexList;
        sprite.tanim = gTitleTexAnims;
        sprite.p.x = 177.0f;
        sprite.p.y = 328.0f;
        sprite.sx = 1.0f;
        sprite.sy = 1.0f;
        sprite.p.z = 0;
        /* matching quirk: this slot read through an s32 */
        ((void (*)(s32)) (*((s32 *) njControl3DSlot)))(4);
        njSetConstantAttr(0xFFFFFFFF, 0x100000);
        gPromptAngle += 4;
        if (gPromptAngle % 360 < 180) {
            color.a = 1.0f;
        } else {
            color.a = sinf(gPromptAngle * 3.141592f / 180.0f) + 1.0f;
        }
        color.r = color.g = color.b = 1.0f;
        (*(void (**)(Argb *))njSetConstantMaterialSlot)(&color);
        njDrawSprite2D(&sprite, 10, -16.0f, 0x22);
        njControl3D(0);
    }
}

/* the title menu: up, down and the choice */
void TitleMenuSelectUpdate(void) {
    switch (titlePad->pressed) {
    case PAD_A:
    case PAD_START:
        SoundPlayEffect(2);
        switch (gTitleCursor) {
        case 0:
            gTitleFading = -1;
            gTitleState |= TITLE_LEAVING;
            FadeBegin(1);
            if (gTitleDebugMenu != 0) {
                gTitleResult = 0;
                if (titlePad->held & PAD_Y) {
                    gTitleResult = NEXT_PROGRAM(PROGRAM_FIELD, 0x10);
                }
            } else {
                gTitleResult = NEXT_PROGRAM(PROGRAM_FIELD, 0x10);
            }
            break;
        case 1:
            gTitleState = TITLE_TO_LOAD;
            FadeBegin(1);
            break;
        case 2:
            gTitleCursor = 0;
            gTitleState = TITLE_DEBUG_MENU;
            break;
        }
        break;
    case PAD_UP:
        SoundPlayEffect(1);
        if (gTitleCursor != 0) {
            gTitleCursor--;
        }
        break;
    case PAD_DOWN:
        SoundPlayEffect(1);
        if (gTitleDebugMenu == 1) {
            if (gTitleCursor < 2) {
                gTitleCursor++;
            }
        } else {
            if (gTitleCursor <= 0) {
                gTitleCursor++;
            }
        }
        break;
    }
}

/* draws the two animated markers, four frames of six ticks each */
void TitleDrawMarkers(NJS_SPRITE *sprite) {
    s32 u = (gMarkerTimer >> 2) * 0x18;
    s32 last;

    gTitleTexAnims[11].u1 = u + 0x50;
    gTitleTexAnims[12].u1 = u + 0x5C;
    last = u + 0x68;
    gTitleTexAnims[11].u2 = u + 0x5C;
    gTitleTexAnims[12].u2 = last;
    sprite->p.x -= 32.0f;
    njDrawSprite2D(sprite, 11, -16.0f, 0x21);
    sprite->p.x += 186.0f;
    sprite->p.y += 2.0f;
    njDrawSprite2D(sprite, 12, -16.0f, 0x21);
    sprite->p.x -= 154.0f;
    sprite->p.y -= 2.0f;
    gMarkerTimer++;
    if ((gMarkerTimer & 0xFFFC) > 0x18) {
        gMarkerTimer = 0;
    }
}

void TitleDrawMenuItems(void) {
    NJS_SPRITE sprite;
    s32 unused[4]; /* matching quirk: the frame is larger than the code needs */

    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.p.z = 0;
    sprite.tlist = &titleScreenTexList;
    sprite.tanim = gTitleTexAnims;
    sprite.sy = 1.0f;
    if (gTitleDebugMenu == 1) {
        sprite.p.x = 248.0f;
        sprite.p.y = 312.0f;
    } else {
        sprite.p.x = 248.0f;
        sprite.p.y = 324.0f;
    }
    if (gTitleCursor != 0) {
        njDrawSprite2D(&sprite, 2, -16.0f, 0x21);
    } else {
        njDrawSprite2D(&sprite, 6, -16.0f, 0x21);
        TitleDrawMarkers(&sprite);
    }
    sprite.p.y += 24.0f;
    if (gTitleCursor != 1) {
        njDrawSprite2D(&sprite, 3, -16.0f, 0x21);
    } else {
        njDrawSprite2D(&sprite, 7, -16.0f, 0x21);
        TitleDrawMarkers(&sprite);
    }
    if (gTitleDebugMenu == 1) {
        sprite.p.y += 24.0f;
        if (gTitleCursor != 2) {
            njDrawSprite2D(&sprite, 4, -16.0f, 0x21);
        } else {
            njDrawSprite2D(&sprite, 8, -16.0f, 0x21);
            TitleDrawMarkers(&sprite);
        }
    }
}

/* the debug menu below it, with a map number to start at */
void TitleDebugMenuUpdate(void) {
    if (titlePad->pressed & PAD_A) {
        SoundPlayEffect(2);
        if (gTitleCursor == 0) {
            gTitleResult = 0;
            gTitleFading = -1;
            FadeBegin(1);
        }
        if (gTitleCursor == 1) {
            gTitleResult = gTitleCursor;
            gTitleFading = -1;
            FadeBegin(1);
        }
        if (gTitleCursor == 2) {
            gTitleResult = (gTitleDebugNumber << 16) + PROGRAM_MOVIE;
            *gTitleSaveData = gTitleDebugNumber & 0x7F;
            gTitleFading = -1;
            FadeBegin(1);
        }
    }
    if (titlePad->pressed & PAD_B) {
        SoundPlayEffect(3);
        gTitleState = TITLE_MENU;
        gTitleCursor = 2;
    }
    if (gTitleCursor == 2) {
        if ((titlePad->pressed & PAD_LEFT) && (titlePad->held & PAD_Y)) {
            SoundPlayEffect(1);
            if (gTitleDebugNumber != 0) {
                gTitleDebugNumber--;
            }
        }
        if ((titlePad->pressed & PAD_RIGHT) && (titlePad->held & PAD_Y)) {
            SoundPlayEffect(1);
            if (gTitleDebugNumber < 0x80) {
                gTitleDebugNumber++;
            }
        }
    }
}

void TitleDrawDebugMenu(void) {
    char text[0x100];

    SetColor(gTitleDebugColor);
    if (gTitleCursor == 0) {
        SetColor(gTitleDebugSelectColor);
    }
    Print(0xD0016, gTitleDebugItem0Text);
    SetColor(gTitleDebugColor);
    if (gTitleCursor == 1) {
        SetColor(gTitleDebugSelectColor);
    }
    Print(0xD0017, gTitleDebugItem1Text);
    Format(text, gTitleDebugItem2Format, gTitleDebugNumber);
    SetColor(gTitleDebugColor);
    if (gTitleCursor == 2) {
        SetColor(gTitleDebugSelectColor);
    }
    Print(0xD0018, text);
    SetColor(gTitleDebugColor);
    if (gTitleCursor == 3) {
        SetColor(gTitleDebugSelectColor);
    }
    Print(0xD0019, gTitleDebugItem3Text);
}

void TitleDebugMenuCursor(void) {
    if (titlePad->pressed & PAD_UP) {
        SoundPlayEffect(1);
        if (gTitleCursor != 0) {
            gTitleCursor -= 1;
        }
    }
    if (titlePad->pressed & PAD_DOWN) {
        SoundPlayEffect(1);
        if (gTitleCursor < 3) {
            gTitleCursor += 1;
        }
    }
}
