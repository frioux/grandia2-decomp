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
extern Windows D_00240198;
extern Vec2f D_00240228;
extern Six D_00240230;
extern s32 gMenuState[];
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern s32 *gMenuEntryLists;
extern s32 gMenuMemberCount;
extern s32 D_002373E4;
extern s32 gMenuFrame;
extern NJS_TEXANIM D_00237AA0[];
extern NJS_TEXANIM D_00237FC0[];
extern NJS_TEXANIM D_002410E0[];
extern NJS_TEXANIM D_00241848[];
extern NJS_TEXANIM D_00241D60[];
extern NJS_TEXANIM D_00241DF0[];
extern NJS_TEXLIST gMenuTexList;
extern Window *gMovingWindows;
extern u16 gMenuPage;
extern Fighter *gMembers;
extern u8 *mapModelTable;
extern s32 gMenuEntryListCounts[];

f32 fabsf(f32 x);
void MenuDrawListedItemDescription(s32 bank, s32 index);
void func_001B8C08();
void func_001B97F0(s32 member, f32 x, f32 y);
void func_001B9A48(s32 member, s32 n, f32 x, f32 y);
void func_001B9CB8(Fighter *fighter, f32 x, f32 y);
void func_001BA210(s32 item, s32 value, f32 x, f32 y);
void func_001BBBC8(s32 n, f32 x, f32 y);
void func_001BBC70(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
void func_001BBCC8(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
void func_001BBD20(s32 n, f32 x, f32 y);
void func_001BBD98(s32 n, f32 x, f32 y, f32 scale);
void func_001BBEA8(s32 width, s32 height, f32 x, f32 y);
void func_001BE7E0(s32 value, NJS_SPRITE *sprite, s32 arg2, u8 digits, f32 pri);
void DrawSprite2D(NJS_SPRITE *sprite, s32 n, f32 pri, u32 attr);
extern s32 D_00246834;

void func_001AD598(void) {
    NJS_SPRITE sprite;
    Windows wins = D_00240198;
    Vec2f tabs = D_00240228;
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
    sprite.tanim = D_00237AA0;
    sprite.tlist = &gMenuTexList;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.ang = 0;
    sprite.p.z = 0.0f;
    if (index != (-1)) {
        s32 item = gMenuEntryLists[(bank << 8) + index];
        if (item != 0) {
            ItemData *data = (ItemData *) (mapModelTable + (item * 0x50));
            if (data->offset != (-1)) {
                extra = (ItemExtra *) (mapModelTable + data->offset);
                func_001BBBC8(extra->unk1, 40.0f, 408.0f);
            } else {
                func_001BBBC8(0, 40.0f, 408.0f);
            }
        }
    }
    sprite.tanim = D_00237AA0;
    sprite.tlist = &gMenuTexList;
    switch (gMenuPage) {
        case 0:
            func_001BBD20(0, 32.0f, 40.0f);
            func_001BBC70(D_00237AA0, 1, 70.0f, 44.0f);
            D_00237AA0[3].texid = 0;
            func_001BBC70(D_00237AA0, 3, wins.w[0].x + 336.0f, wins.w[0].y);
            func_001BBCC8(D_002410E0, 0x1E, wins.w[0].x + 360.0f, wins.w[0].y);
            func_001BBCC8(D_002410E0, 0x1F, wins.w[0].x + 456.0f, wins.w[0].y);
            for (i = 0; i < 6; i++) {
            Six icons = D_00240230;
            func_001BBCC8(D_00237AA0, i + 5, tabs.x + (i * 48.0f), tabs.y);
            if (bank == i) {
                func_001BBCC8(D_00241848, icons.v[i], wins.w[0].x + 24.0f, wins.w[0].y);
                D_00237AA0[3].texid = 1;
                func_001BBC70(D_00237AA0, 3, wins.w[0].x + 48.0f, wins.w[0].y);
            }
        }
            do {
        }
        while (0);
            D_00237AA0[3].texid = 1;
            func_001BBC70(D_00237AA0, 3, wins.w[0].x + 48.0f, wins.w[0].y);
            func_001BBCC8(D_00241DF0, 0, ((tabs.x - 24.0f) + ((bank * 24.0f) * 2.0f)) - fabsf((gMenuFrame % 24) - 12.0f), tabs.y);
            func_001BBCC8(D_00241DF0, 1, ((tabs.x + 24.0f) + ((bank * 24.0f) * 2.0f)) + fabsf((gMenuFrame % 24) - 12.0f), tabs.y);
            sprite.p.x = wins.w[0].x + 216.0f;
            sprite.p.y = wins.w[0].y;
            sprite.tlist = &gMenuTexList;
            sprite.tanim = D_002410E0;
            if (gMenuEntryListCounts[bank] != 0) {
            func_001BE7E0(index + 1, &sprite, 1, 3, -16.0f);
        } else {
            func_001BE7E0(0, &sprite, 1, 3, -16.0f);
        }
            DrawSprite2D(&sprite, 0xC, -16.0f, 0x22);
            sprite.p.x += 12.0f;
            func_001BE7E0(gMenuEntryListCounts[bank], &sprite, 1, 3, -16.0f);
            if (gMenuEntryListCounts[bank] != 0) {
            s32 row;
            D_00237AA0[4].texid = 3;
            for (row = 0; row < 8; row++) {
                s32 col;
                for (col = 0; (col < 2) && (((D_00246834 + col) + (row * 2)) < gMenuEntryListCounts[bank]); col++) {
                    func_001BA210(gMenuEntryLists[(bank << 8) + ((D_00246834 + col) + (row * 2))], D_00237AA0[4].texid, wins.w[0].x + (col * 288.0f), (wins.w[0].y + 48.0f) + (row * 26.0f));
                    D_00237AA0[4].texid++;
                }
            }
            do {
            }
            while (0);
            if (D_00246834 > 0) {
                func_001BBCC8(D_00241DF0, 2, (wins.w[0].x + 8.0f) + 504.0f, (wins.w[0].y - 32.0f) - fabsf((gMenuFrame % 24) - 12.0f));
            }
            if ((D_00246834 + 0x10) < gMenuEntryListCounts[bank]) {
                func_001BBCC8(D_00241DF0, 3, (wins.w[0].x + 8.0f) + 504.0f, (wins.w[0].y + (wins.w[0].height - 12.0f)) + fabsf((gMenuFrame % 24) - 12.0f));
            }
            func_001BBEA8(0x108, 0x18, wins.w[0].x + ((index % 2) * 288.0f), (wins.w[0].y + 48.0f) + (((index - D_00246834) / 2) * 26.0f));
            func_001B8C08(i);
            if (D_002373E4 & 0x40) {
                D_002373E4 &= ~0x40;
                MenuDrawListedItemDescription(bank, index);
            } else
                if (D_002373E4 & 0x80) {
                D_002373E4 = (D_002373E4 & (~0x80)) | 0x40;
            }
        }
            break;
        case 0x100:
        case 0x110:
        case 0x120:
        case 0x130:
            func_001BBD20(0, wins.w[2].x, wins.w[2].y - 56.0f);
            func_001BBC70(D_00237AA0, 1, wins.w[2].x + 48.0f, (wins.w[2].y - 48.0f) - 4.0f);
            func_001BA210(gMenuEntryLists[(bank << 8) + index], 2, wins.w[2].x, wins.w[2].y);
            if (gMenuPage == 0x130) {
            if ((extra->unk1D == 0x3D) || (extra->unk1D == 0x4A)) {
                func_001BBD98(4, 272.0f, 288.0f, 0.75f);
            }
            if (extra->unk1D == 0x3E) {
                func_001BBD98(4, 272.0f, 312.0f, 0.75f);
            }
            D_00237AA0[3].texid = 1;
            func_001BBC70(D_00237AA0, 3, wins.w[1].x + 24.0f, wins.w[1].y);
        } else {
            func_001BBCC8(D_00241D60, icon, win->x, win->y - 48.0f);
            func_001BBCC8(D_00237FC0, icon, win->x + 32.0f, win->y - 48.0f);
            func_001BBCC8(D_00241DF0, 2, (cursor * 148.0f) + 40.0f, 120.0f - fabsf((gMenuFrame % 24) - 12.0f));
            if (gMenuPage == 0x110) {
                for (i = 0; i < gMenuMemberCount; i++) {
                    if (i != cursor) {
                        func_001BBCC8(D_00241DF0, 2, (i * 148.0f) + 40.0f, 120.0f);
                    }
                }
            } else {
                D_00237AA0[3].texid = 1;
                func_001BBC70(D_00237AA0, 3, wins.w[1].x + 24.0f, wins.w[1].y);
            }
            switch (gMenuPage) {
                case 0x100:
                case 0x110:
                    func_001B97F0(member, win->x + 24.0f, win->y);
                    func_001B9CB8(fighter, win->x + 24.0f, win->y + 72.0f);
                    break;
                case 0x120:
                    func_001B9A48(member, 0x14, win->x, win->y + 8.0f);
                    func_001B9CB8(fighter, win->x + 48.0f, win->y + 88.0f);
                    break;
            }
        }
            break;
    }
}
