/* Score 405: only registers and order differ.
   - `next = slot + 1` taken in the card's own path (latch `slot = next`) gets the code right:
     slot + 24 computed and stored before the loop over k (900 before).
   - Left: slot is in s6 for s5 and index * 4 in s7 for s8, k in s0 for s4 (so 24 and
     gMenuFrame's address move too), before/after in s5/s4 for s7/s6, slot + 24 is computed
     after the second memcpy's arguments, and two lui use other registers.
   - 430: the same with k = 0 in a do-while, `next = slot + 1` at the loop's top, and a second
     `next = slot + 1` in an else of ItemCanMemberUse (a third use of slot, which ranks it
     above before/after): only the placing of slot + 1, the tail's `slot += 24` and the
     registers of two lui differ. k = 0 must come before the second memcpy in the first
     scheduling pass and slot + 1 before that call's `li a2` to get reload's a2.
   - The permuter reaches 310 with a dead condition that reads slot once more (not kept): one
     more use of slot does rank it above before/after.
   - Ruled out: card = slot copies, index instead of a pointer, inline helpers for the arrows,
     do {} while (0) blocks, s16 before/after. */
#include "common.h"
#include "field_draw.h"

typedef struct {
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

typedef struct {
    u8 unk0[0x34];
    s16 stats[4];
    u8 unk3C[0x30];
} Chara;

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 x;
    f32 y;
    s32 unk10;
    s32 unk14;
} MemberSlot;

extern NJS_TEXANIM D_00242870;
extern NJS_TEXANIM gMenuNumberAnim[];
extern NJS_TEXLIST msgFaceTexList;
extern NJS_TEXLIST gMenuTexList;
extern MemberSlot *gShopCards;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern volatile s32 gMenuFrame;
extern s32 gShopScreen;
extern Chara *gMembers;
extern s32 *gMenuItemLists;
extern void ShopCardsStep(void);
extern s32 ItemCanMemberUse(s32 member, s32 item);
extern s32 MemberEquip(Chara *chara, s32 slot, s32 item, s32 arg3);
extern void MemberRecalcStats(Chara *chara, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void ShopDrawMemberCards(void) {
    NJS_SPRITE sprite;
    NJS_TEXANIM anim = D_00242870;
    Chara chara[2];
    MemberSlot *slot = gShopCards;
    s32 i;
    s32 k;
    s32 index; s32 sel; s32 cat;
    s32 member;
    MemberSlot *next;
    s32 before;
    s32 after;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    ShopCardsStep();
    for (i = 0; i < gMenuMemberCount; slot = next, i++) {
        sprite.p.x = slot->x;
        member = gMenuMembers[i];
        sprite.tlist = &msgFaceTexList;
        sprite.p.y = slot->y;
        sprite.tanim = &anim;
        anim.texid = i;
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
        if (gShopScreen & 0xFF) {
            sprite.tlist = &gMenuTexList;
            sprite.tanim = gMenuNumberAnim;
            if ((gShopScreen & 0xF00) == 0x100) {
                cat = gShopCursor.category; sel = gShopCursor.selected;
            } else {
                cat = gShopCursor.sellCategory; sel = gShopCursor.sellSelected;
            }
            index = (cat << 8) + sel;
            if (ItemCanMemberUse(member, gMenuItemLists[index]) != 0) {
                Chara *source = &gMembers[member];
                (*(s32 (**)(void *, void *, s32))memcpySlot)(&chara[0], source, 0x6C);
                (*(s32 (**)(void *, void *, s32))memcpySlot)(&chara[1], source, 0x6C);
                MemberRecalcStats(&chara[0], 0, 0, 0, 3);
                MemberRecalcStats(&chara[1], 0, 0, 0, 3);
                MemberEquip(&chara[0], -1, 0, 3);
                MemberEquip(&chara[1], -1, *((s16 *) (&gMenuItemLists[index])), 0);
                next = slot + 1; /* matching quirk */
                for (k = 0; k < 4; k++) {
                    switch (k) {
                        case 0:
                            before = chara[0].stats[0];
                            after = chara[1].stats[0];
                            break;
                        case 1:
                            before = chara[0].stats[1];
                            after = chara[1].stats[1];
                            break;
                        case 2:
                            before = chara[0].stats[2];
                            after = chara[1].stats[2];
                            break;
                        case 3:
                            before = chara[0].stats[3];
                            after = chara[1].stats[3];
                            break;
                    }
                    if (after != before) {
                        if (after < before) {
                            sprite.p.y = slot->y - __builtin_fabsf(((gMenuFrame + (k * 4)) % 24) - 12.0f);
                            DrawSprite2D(&sprite, 25, -15.0f, 0x22);
                        } else {
                            sprite.p.y = slot->y - __builtin_fabsf(((gMenuFrame + (k * 4)) % 24) - 12.0f);
                            DrawSprite2D(&sprite, 26, -15.0f, 0x22);
                        }
                    }
                    sprite.p.x += 24.0f;
                }
                continue;
            }
        }
        next = slot + 1;
    }
}
