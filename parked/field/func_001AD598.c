/* PARKED at score 4555: 6598: the item list screen; the bank and row are kept in registers where the disc spills them */
#include "common.h"

typedef struct  {
    f32 x;
    f32 y;
    f32 z;
} NJS_POINT3;
typedef struct  {
    f32 x;
    f32 y;
} NJS_POINT2;
typedef struct NJS_TEXLIST NJS_TEXLIST;
typedef struct  {
    s16 sx;
    s16 sy;
    s16 cx;
    s16 cy;
    s16 u1;
    s16 v1;
    s16 u2;
    s16 v2;
    s16 texid;
    u16 attr;
} NJS_TEXANIM;
typedef struct  {
    NJS_POINT3 p;
    f32 sx;
    f32 sy;
    s32 ang;
    NJS_TEXLIST *tlist;
    NJS_TEXANIM *tanim;
} NJS_SPRITE;
typedef struct  {
    NJS_POINT2 *p;
    void *col;
    void *tex;
    u32 num;
} NJS_POINT2COL;
typedef struct  {
    f32 unk0;
    f32 unk4;
    f32 x;
    f32 y;
    f32 spriteY;
} ScreenScale;
extern ScreenScale gScreenScale[];
extern s32 gScreenScaleIndex;

typedef struct  {
    s32 unk0;
    s32 width;
    s32 height;
    f32 x;
    f32 y;
    f32 alpha;
    f32 pri;
} MenuWindow;
typedef struct  {
    MenuWindow window;
    f32 dx;
    f32 dy;
    s32 frames;
} MovingWindow;
void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
void ScreenUnscalePoint(void *a, void *b, NJS_POINT2 *out);
s32 SplitDigits(s32 value, u8 *digits);
typedef struct  {
    s32 unk0;
    s32 unk4;
    s32 height;
    f32 x;
    f32 y;
    s32 unk14;
    s32 unk18;
} Window;
typedef struct  {
    Window w[5];
} Windows;
typedef struct  {
    f32 x;
    f32 y;
} Vec2f;
typedef struct  {
    u8 v[6];
} Six;
typedef struct  {
    u8 pad0[0x48];
    s32 offset;
    u8 pad4C[4];
} ItemData;
typedef struct  {
    u8 unk0;
    s8 unk1;
    u8 pad2[0x1B];
    u8 unk1D;
} ItemExtra;
typedef struct  {
    u8 pad0[0x6C];
} Fighter;
extern Windows gMenuItemWindowPlaces;
extern Vec2f gMenuItemTabPosInit;
extern Six gMenuItemIconsInit;
extern s32 gMenuState[];
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern s32 *gMenuEntryLists;
extern s32 gMenuMemberCount;
extern s32 gMenuRedrawFlags;
extern s32 gMenuFrame;
extern NJS_TEXANIM gMenuItemAnims[];
extern NJS_TEXANIM gMenuMemberLabelAnim[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM gMenuItemIconAnim[];
extern NJS_TEXANIM gMenuMemberMarkAnim[];
extern NJS_TEXANIM gMenuArrowAnim[];
extern NJS_TEXLIST gMenuTexList;
extern Window *gMovingWindows;
extern u16 gMenuPage;
extern Fighter *gMembers;
extern u8 *gItemTable;
extern s32 gMenuEntryListCounts[];

f32 fabsf(f32 x);
void MenuDrawListedItemDescription(s32 bank, s32 index);
void MenuDrawDescriptionText();
void MenuDrawMemberLevel(s32 member, f32 x, f32 y);
void MenuDrawMemberStat(s32 member, s32 n, f32 x, f32 y);
void MenuDrawMemberAilments(Fighter *fighter, f32 x, f32 y);
void MenuDrawItemRow(s32 item, s32 value, f32 x, f32 y);
void MenuDrawSkillKindIcon(s32 n, f32 x, f32 y);
void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
void MenuDrawArrowScaled(s32 n, f32 x, f32 y, f32 scale);
void MenuDrawHighlightBar(s32 width, s32 height, f32 x, f32 y);
void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, s32 arg2, u8 digits, f32 pri);
void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
extern s32 gMenuListTop;

void MenuItemDrawPage(void) {
    NJS_SPRITE sprite;
    Windows wins = gMenuItemWindowPlaces;
    Vec2f tabs = gMenuItemTabPosInit;
    s32 bank;
    s32 cursor;
    s32 member;
    s32 icon;
    Fighter *fighter;
    s32 index = gMenuState[1];
    Window *win;
    ItemExtra *extra;
    s32 i;
    cursor = gMenuState[2];
    bank = (((union { __typeof__(gMenuState[0]) v; char b; } *) &(gMenuState[0]))->v);
    win = gMovingWindows;
    icon = gMenuMemberStates[cursor];
    member = gMenuMembers[cursor];
    fighter = &gMembers[member];
    sprite.tanim = gMenuItemAnims;
    sprite.tlist = &gMenuTexList;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.ang = 0;
    sprite.p.z = 0.0f;
    if (index != (-1)) {
        s32 item = gMenuEntryLists[(bank << 8) + index];
        if (item != 0) {
            ItemData *data = (ItemData *) (gItemTable + (item * 0x50));
            if (data->offset != (-1)) {
                extra = (ItemExtra *) (gItemTable + data->offset);
                MenuDrawSkillKindIcon(extra->unk1, 40.0f, 408.0f);
            } else {
                MenuDrawSkillKindIcon(0, 40.0f, 408.0f);
            }
        }
    }
    sprite.tanim = gMenuItemAnims;
    sprite.tlist = &gMenuTexList;
    switch (gMenuPage) {
        case 0:
            MenuDrawScreenIcon(0, 32.0f, 40.0f);
            MenuDrawTextCell(gMenuItemAnims, 1, 70.0f, 44.0f);
            gMenuItemAnims[3].texid = 0;
            MenuDrawTextCell(gMenuItemAnims, 3, wins.w[0].x + 336.0f, wins.w[0].y);
            MenuDrawCell(gMenuDigitAnim, 0x1E, wins.w[0].x + 360.0f, wins.w[0].y);
            MenuDrawCell(gMenuDigitAnim, 0x1F, wins.w[0].x + 456.0f, wins.w[0].y);
            for (i = 0; i < 6; i++) {
            Six icons = gMenuItemIconsInit;
            MenuDrawCell(gMenuItemAnims, i + 5, tabs.x + (i * 48.0f), tabs.y);
            if (bank == i) {
                MenuDrawCell(gMenuItemIconAnim, icons.v[i], wins.w[0].x + 24.0f, wins.w[0].y);
                gMenuItemAnims[3].texid = 1;
                MenuDrawTextCell(gMenuItemAnims, 3, wins.w[0].x + 48.0f, wins.w[0].y);
            }
        }
            do {
        }
        while (0);
            gMenuItemAnims[3].texid = 1;
            MenuDrawTextCell(gMenuItemAnims, 3, wins.w[0].x + 48.0f, wins.w[0].y);
            MenuDrawCell(gMenuArrowAnim, 0, ((tabs.x - 24.0f) + ((bank * 24.0f) * 2.0f)) - fabsf((gMenuFrame % 24) - 12.0f), tabs.y);
            MenuDrawCell(gMenuArrowAnim, 1, ((tabs.x + 24.0f) + ((bank * 24.0f) * 2.0f)) + fabsf((gMenuFrame % 24) - 12.0f), tabs.y);
            sprite.p.x = wins.w[0].x + 216.0f;
            sprite.p.y = wins.w[0].y;
            sprite.tlist = &gMenuTexList;
            sprite.tanim = gMenuDigitAnim;
            if (gMenuEntryListCounts[bank] != 0) {
            MenuDrawNumber(index + 1, &sprite, 1, 3, -16.0f);
        } else {
            MenuDrawNumber(0, &sprite, 1, 3, -16.0f);
        }
            DrawSprite2D(&sprite, 0xC, -16.0f, 0x22);
            sprite.p.x += 12.0f;
            MenuDrawNumber(gMenuEntryListCounts[bank], &sprite, 1, 3, -16.0f);
            if (gMenuEntryListCounts[bank] != 0) {
            s32 row;
            gMenuItemAnims[4].texid = 3;
            for (row = 0; row < 8; row++) {
                s32 col;
                for (col = 0; (col < 2) && (((gMenuListTop + col) + (row * 2)) < gMenuEntryListCounts[bank]); col++) {
                    MenuDrawItemRow(gMenuEntryLists[(bank << 8) + ((gMenuListTop + col) + (row * 2))], gMenuItemAnims[4].texid, wins.w[0].x + (col * 288.0f), (wins.w[0].y + 48.0f) + (row * 26.0f));
                    gMenuItemAnims[4].texid++;
                }
            }
            do {
            }
            while (0);
            if (gMenuListTop > 0) {
                MenuDrawCell(gMenuArrowAnim, 2, (wins.w[0].x + 8.0f) + 504.0f, (wins.w[0].y - 32.0f) - fabsf((gMenuFrame % 24) - 12.0f));
            }
            if ((gMenuListTop + 0x10) < gMenuEntryListCounts[bank]) {
                MenuDrawCell(gMenuArrowAnim, 3, (wins.w[0].x + 8.0f) + 504.0f, (wins.w[0].y + (wins.w[0].height - 12.0f)) + fabsf((gMenuFrame % 24) - 12.0f));
            }
            MenuDrawHighlightBar(0x108, 0x18, wins.w[0].x + ((index % 2) * 288.0f), (wins.w[0].y + 48.0f) + (((index - gMenuListTop) / 2) * 26.0f));
            MenuDrawDescriptionText(i);
            if (gMenuRedrawFlags & 0x40) {
                gMenuRedrawFlags &= ~0x40;
                MenuDrawListedItemDescription(bank, index);
            } else
                if (gMenuRedrawFlags & 0x80) {
                gMenuRedrawFlags = (gMenuRedrawFlags & (~0x80)) | 0x40;
            }
        }
            break;
        case 0x100:
        case 0x110:
        case 0x120:
        case 0x130:
            MenuDrawScreenIcon(0, wins.w[2].x, wins.w[2].y - 56.0f);
            MenuDrawTextCell(gMenuItemAnims, 1, wins.w[2].x + 48.0f, (wins.w[2].y - 48.0f) - 4.0f);
            MenuDrawItemRow(gMenuEntryLists[(bank << 8) + index], 2, wins.w[2].x, wins.w[2].y);
            if (gMenuPage == 0x130) {
            if ((extra->unk1D == 0x3D) || (extra->unk1D == 0x4A)) {
                MenuDrawArrowScaled(4, 272.0f, 288.0f, 0.75f);
            }
            if (extra->unk1D == 0x3E) {
                MenuDrawArrowScaled(4, 272.0f, 312.0f, 0.75f);
            }
            gMenuItemAnims[3].texid = 1;
            MenuDrawTextCell(gMenuItemAnims, 3, wins.w[1].x + 24.0f, wins.w[1].y);
        } else {
            MenuDrawCell(gMenuMemberMarkAnim, icon, win->x, win->y - 48.0f);
            MenuDrawCell(gMenuMemberLabelAnim, icon, win->x + 32.0f, win->y - 48.0f);
            MenuDrawCell(gMenuArrowAnim, 2, (cursor * 148.0f) + 40.0f, 120.0f - fabsf((gMenuFrame % 24) - 12.0f));
            if (gMenuPage == 0x110) {
                for (i = 0; i < gMenuMemberCount; i++) {
                    if (i != cursor) {
                        MenuDrawCell(gMenuArrowAnim, 2, (i * 148.0f) + 40.0f, 120.0f);
                    }
                }
            } else {
                gMenuItemAnims[3].texid = 1;
                MenuDrawTextCell(gMenuItemAnims, 3, wins.w[1].x + 24.0f, wins.w[1].y);
            }
            switch (gMenuPage) {
                case 0x100:
                case 0x110:
                    MenuDrawMemberLevel(member, win->x + 24.0f, win->y);
                    MenuDrawMemberAilments(fighter, win->x + 24.0f, win->y + 72.0f);
                    break;
                case 0x120:
                    MenuDrawMemberStat(member, 0x14, win->x, win->y + 8.0f);
                    MenuDrawMemberAilments(fighter, win->x + 48.0f, win->y + 88.0f);
                    break;
            }
        }
            break;
    }
}
