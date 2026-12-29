/* Parked: score 35. Only two registers: i * 120 ($s0 on the disc) and the constant 3 ($s1) are swapped;
 * their priorities in the global allocation are 0.1148 and 0.1154. One instruction less in the life of
 * i * 120, or two more in the rest of the loop over k, would do it. next is what keeps the i + 1 of the
 * outer loop before the first memcpy with k = 0 behind it. */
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
    s32 line;
    s32 busy;
    s32 unk8;
    s32 unkC;
    s32 category;
    s32 selected;
    s32 multiple;
    s32 unk1C;
    s32 sellCategory;
    s32 sellSelected;
    s32 stack;
} ShopState;
extern ShopState gShopCursor;
extern s32 gMenuItemListCounts[5];

typedef struct  {
    u8 unk0[0x34];
    s16 stats[4];
    u8 unk3C[0x30];
} Chara;
typedef struct  {
    s32 value;
    s32 digits;
    s32 padding;
    f32 pri;
    s32 color;
    s32 wide;
    s32 suffix;
} Number;
extern NJS_TEXANIM gShopTextAnim[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern MovingWindow *gMovingWindows;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern Chara *gMembers;
extern s32 *gMenuItemLists;
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawRainbowCursor(s32 width, s32 height, f32 x, f32 y);
extern void MenuDrawNumber(s32 value, f32 pri, NJS_SPRITE *sprite, s32 arg2, u8 digits);
extern void MenuDrawNumberEx(NJS_SPRITE *sprite, Number *number);
extern void ShopDrawMemberCards(void);
extern void ShopDrawTotals(void);
extern void ShopDrawConfirm(s32 multiple);
extern void ShopDrawPriceLine(void);
extern s32 ItemCanMemberUse(s32 member, s32 item);
extern s32 MemberEquip(Chara *chara, s32 slot, s32 item, s32 arg3);
extern void MemberRecalcStats(Chara *chara, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void ShopDrawBuyEquipPage(void) {
    NJS_SPRITE sprite;
    Chara chara[2];
    Number number;
    MovingWindow *window = gMovingWindows;
    s32 category = gShopCursor.category;
    s32 selected = gShopCursor.selected;
    s32 multiple = gShopCursor.multiple;
    s32 unk1C = gShopCursor.unk1C;
    s32 i;
    s32 k;
    s32 member;
    s32 change;
    s32 next;
    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = gShopTextAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    ShopDrawTotals();
    ShopDrawPriceLine();
    ShopDrawConfirm(multiple);
    MenuDrawTextCell(gShopTextAnim, 11, window[4].window.x + 24.0f, window[4].window.y + 120.0f);
    MenuDrawTextCell(gShopTextAnim, 13, window[4].window.x + 384.0f, window[4].window.y + 120.0f);
    MenuDrawCell(gMenuDigitAnim, 32, window[4].window.x + 408.0f, window[4].window.y + 120.0f);
    gShopTextAnim[6].texid = 15;
    for (i = 0; i < 4; i++) {
        sprite.p.x = window[4].window.x;
        sprite.p.y = window[4].window.y + (i * 24);
        DrawSprite2D(&sprite, 6, -16.0f, 0x22);
        gShopTextAnim[6].texid++;
    }
    for (i = 0; i < gMenuMemberCount; i++) {
        member = gMenuMembers[i];
        if (ItemCanMemberUse(member, gMenuItemLists[(category << 8) + selected]) != 0) {
            Chara *source;
            next = i + 1;
            source = &gMembers[member];
            k = 0;
            ((s32 (*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))(&chara[0], source, 0x6C);
            ((s32 (*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))(&chara[1], source, 0x6C);
            MemberRecalcStats(&chara[0], 0, 0, 0, 3);
            MemberRecalcStats(&chara[1], 0, 0, 0, 3);
            MemberEquip(&chara[0], -1, 0, 3);
            MemberEquip(&chara[1], -1, *((s16 *) (&gMenuItemLists[(category << 8) + selected])), 0);
            number.padding = 1;
            number.pri = -16.0f;
            number.digits = 3;
            number.wide = 0;
            for (; k < 4; k++) {
                sprite.tlist = &gMenuTexList;
                sprite.tanim = gMenuDigitAnim;
                sprite.p.x = (window[4].window.x + 120.0f) + ((next - 1) * 120);
                sprite.p.y = (window[4].window.y + (k * 24)) + 4.0f;
                switch (k) {
                    case 0:
                        MenuDrawNumber(chara[0].stats[0], -16.0f, &sprite, 1, 3);
                        break;
                    case 1:
                        MenuDrawNumber(chara[0].stats[1], -16.0f, &sprite, 1, 3);
                        break;
                    case 2:
                        MenuDrawNumber(chara[0].stats[2], -16.0f, &sprite, 1, 3);
                        break;
                    case 3:
                        MenuDrawNumber(chara[0].stats[3], -16.0f, &sprite, 1, 3);
                        break;
                }
                sprite.p.x = ((window[4].window.x + 120.0f) + ((next - 1) * 120)) + 36.0f;
                switch (k) {
                    case 0:
                        number.value = chara[1].stats[0];
                        change = number.value - chara[0].stats[0];
                        break;
                    case 1:
                        number.value = chara[1].stats[1];
                        change = number.value - chara[0].stats[1];
                        break;
                    case 2:
                        number.value = chara[1].stats[2];
                        change = number.value - chara[0].stats[2];
                        break;
                    case 3:
                        number.value = chara[1].stats[3];
                        change = number.value - chara[0].stats[3];
                        break;
                }
                if (change != 0) {
                    sprite.tlist = &gMenuTextTexList;
                    sprite.tanim = gShopTextAnim;
                    DrawSprite2D(&sprite, 5, -16.0f, 0x22);
                    sprite.p.x += 24.0f;
                    number.color = 0;
                    number.suffix = 0;
                    if (change > 0) {
                        number.color = 3;
                    } else
                        if (change < 0) {
                        number.color = 2;
                    }
                    MenuDrawNumberEx(&sprite, &number);
                }
            }
        }
    }
    MenuDrawRainbowCursor(104, 104, ((window[2].window.x + 120.0f) + (unk1C * 120)) - 4.0f, (window[2].window.y + 72.0f) - 4.0f);
    ShopDrawMemberCards();
}
