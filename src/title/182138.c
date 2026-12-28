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
extern Pad *D_00187C6C;
extern s32 D_00187A84;
extern s32 D_00187A88;
extern u32 D_00187A94;
extern s8 D_00187C18;
extern s32 D_00187C1C;
extern u8 D_00187C20;
extern s32 D_00187C24;
extern s32 D_00187C28;
extern s32 *D_0018BA78;
extern char D_0018D010[];
extern char D_0018D020[];
extern char D_0018D030[];
extern char D_0018D040[];
extern void func_00182008(NJS_SPRITE *sprite);
extern s32 func_00179B70(s16 arg0);
extern s32 func_00179CD8(s32 mode);

#define Draw (*(s32 (**)(NJS_SPRITE *, s32, f32, u32))njDrawSprite2DSlot)
#define SetColor (*(void (**)(s32))njPrintColorSlot)
#define Print (*(void (**)(s32, char *))njPrintCSlot)
#define Format (*(void (**)(char *, char *, s32))sprintfSlot)

void func_00182138(void) {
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
    if (D_00187C1C != 0) {
        Draw(&sprite, 2, -16.0f, 0x21);
    } else {
        Draw(&sprite, 6, -16.0f, 0x21);
        func_00182008(&sprite);
    }
    sprite.p.y += 24.0f;
    if (D_00187C1C != 1) {
        Draw(&sprite, 3, -16.0f, 0x21);
    } else {
        Draw(&sprite, 7, -16.0f, 0x21);
        func_00182008(&sprite);
    }
    if (D_00187C28 == 1) {
        sprite.p.y += 24.0f;
        if (D_00187C1C != 2) {
            Draw(&sprite, 4, -16.0f, 0x21);
        } else {
            Draw(&sprite, 8, -16.0f, 0x21);
            func_00182008(&sprite);
        }
    }
}

void func_00182318(void) {
    if (D_00187C6C->pressed & 4) {
        func_00179B70(2);
        if (D_00187C1C == 0) {
            D_00187C24 = 0;
            D_00187C18 = -1;
            func_00179CD8(1);
        }
        if (D_00187C1C == 1) {
            D_00187C24 = D_00187C1C;
            D_00187C18 = -1;
            func_00179CD8(1);
        }
        if (D_00187C1C == 2) {
            D_00187C24 = (D_00187A94 << 16) + 4;
            *D_0018BA78 = D_00187A94 & 0x7F;
            D_00187C18 = -1;
            func_00179CD8(1);
        }
    }
    if (D_00187C6C->pressed & 2) {
        func_00179B70(3);
        D_00187C20 = 1;
        D_00187C1C = 2;
    }
    if (D_00187C1C == 2) {
        if ((D_00187C6C->pressed & 0x40) && (D_00187C6C->held & 0x200)) {
            func_00179B70(1);
            if (D_00187A94 != 0) {
                D_00187A94--;
            }
        }
        if ((D_00187C6C->pressed & 0x80) && (D_00187C6C->held & 0x200)) {
            func_00179B70(1);
            if (D_00187A94 < 0x80) {
                D_00187A94++;
            }
        }
    }
}

void func_001824D8(void) {
    char text[0x100];

    SetColor(D_00187A84);
    if (D_00187C1C == 0) {
        SetColor(D_00187A88);
    }
    Print(0xD0016, D_0018D010);
    SetColor(D_00187A84);
    if (D_00187C1C == 1) {
        SetColor(D_00187A88);
    }
    Print(0xD0017, D_0018D020);
    Format(text, D_0018D030, D_00187A94);
    SetColor(D_00187A84);
    if (D_00187C1C == 2) {
        SetColor(D_00187A88);
    }
    Print(0xD0018, text);
    SetColor(D_00187A84);
    if (D_00187C1C == 3) {
        SetColor(D_00187A88);
    }
    Print(0xD0019, D_0018D040);
}
