#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u8 unk0[8];
    s32 held;
    u8 unkC[4];
    u32 pressed;
} Pad;

extern NJS_TEXLIST D_00187C60;
extern NJS_TEXANIM D_0018C180[];
extern Pad *titlePad;
extern s32 D_00187A84;
extern s32 D_00187A88;
extern u32 D_00187A94;
extern s8 gTitleFading;
extern s32 gTitleCursor;
extern u8 gTitleState;
extern s32 gTitleResult;
extern s32 D_00187C28;
extern s32 *D_0018BA78;
extern char D_0018D010[];
extern char D_0018D020[];
extern char D_0018D030[];
extern char D_0018D040[];
extern void TitleDrawMarkers(NJS_SPRITE *sprite);
extern s32 func_00179B70(s16 arg0);
extern s32 FadeBegin(s32 mode);

#define Draw (*(s32 (**)(NJS_SPRITE *, s32, f32, u32))njDrawSprite2DSlot)
#define SetColor (*(void (**)(s32))njPrintColorSlot)
#define Print (*(void (**)(s32, char *))njPrintCSlot)
#define Format (*(void (**)(char *, char *, s32))sprintfSlot)

void TitleDrawMenuItems(void) {
    NJS_SPRITE sprite;
    s32 unused[4];

    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.p.z = 0;
    sprite.tlist = &D_00187C60;
    sprite.tanim = D_0018C180;
    sprite.sy = 1.0f;
    if (D_00187C28 == 1) {
        sprite.p.x = 248.0f;
        sprite.p.y = 312.0f;
    } else {
        sprite.p.x = 248.0f;
        sprite.p.y = 324.0f;
    }
    if (gTitleCursor != 0) {
        Draw(&sprite, 2, -16.0f, 0x21);
    } else {
        Draw(&sprite, 6, -16.0f, 0x21);
        TitleDrawMarkers(&sprite);
    }
    sprite.p.y += 24.0f;
    if (gTitleCursor != 1) {
        Draw(&sprite, 3, -16.0f, 0x21);
    } else {
        Draw(&sprite, 7, -16.0f, 0x21);
        TitleDrawMarkers(&sprite);
    }
    if (D_00187C28 == 1) {
        sprite.p.y += 24.0f;
        if (gTitleCursor != 2) {
            Draw(&sprite, 4, -16.0f, 0x21);
        } else {
            Draw(&sprite, 8, -16.0f, 0x21);
            TitleDrawMarkers(&sprite);
        }
    }
}

void TitleDebugMenuUpdate(void) {
    if (titlePad->pressed & 4) {
        func_00179B70(2);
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
            gTitleResult = (D_00187A94 << 16) + 4;
            *D_0018BA78 = D_00187A94 & 0x7F;
            gTitleFading = -1;
            FadeBegin(1);
        }
    }
    if (titlePad->pressed & 2) {
        func_00179B70(3);
        gTitleState = 1;
        gTitleCursor = 2;
    }
    if (gTitleCursor == 2) {
        if ((titlePad->pressed & 0x40) && (titlePad->held & 0x200)) {
            func_00179B70(1);
            if (D_00187A94 != 0) {
                D_00187A94--;
            }
        }
        if ((titlePad->pressed & 0x80) && (titlePad->held & 0x200)) {
            func_00179B70(1);
            if (D_00187A94 < 0x80) {
                D_00187A94++;
            }
        }
    }
}

void TitleDrawDebugMenu(void) {
    char text[0x100];

    SetColor(D_00187A84);
    if (gTitleCursor == 0) {
        SetColor(D_00187A88);
    }
    Print(0xD0016, D_0018D010);
    SetColor(D_00187A84);
    if (gTitleCursor == 1) {
        SetColor(D_00187A88);
    }
    Print(0xD0017, D_0018D020);
    Format(text, D_0018D030, D_00187A94);
    SetColor(D_00187A84);
    if (gTitleCursor == 2) {
        SetColor(D_00187A88);
    }
    Print(0xD0018, text);
    SetColor(D_00187A84);
    if (gTitleCursor == 3) {
        SetColor(D_00187A88);
    }
    Print(0xD0019, D_0018D040);
}
