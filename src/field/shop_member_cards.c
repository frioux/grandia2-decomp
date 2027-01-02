/* The shop: the members' cards along the bottom. */
#include "common.h"
#include "slots.h"
#include "field_draw.h"
#include "field_member.h"
#include "field_shop.h"

extern NJS_TEXANIM gShopFaceAnim;
extern NJS_TEXANIM gMenuNumberAnim[];
extern NJS_TEXLIST msgFaceTexList;
extern NJS_TEXLIST gMenuTexList;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern volatile s32 gMenuFrame;
extern s32 gShopScreen;
extern s32 *gMenuItemLists; /* five lists of 0x100 item numbers */
extern void ShopCardsStep(void);
extern s32 ItemCanMemberUse(s32 member, s32 item);
extern s32 MemberEquip(SaveMember *member, s32 slot, s32 item, s32 mode);
extern void MemberRecalcStats(SaveMember *member, s32 slot, s32 item, s32 level, s32 mode);

/* the members' faces along the bottom of the shop, and over each the arrows that
 * say which stats the chosen item would raise or lower */
void ShopDrawMemberCards(void) {
    NJS_SPRITE sprite;
    NJS_TEXANIM anim = gShopFaceAnim;
    SaveMember copies[2]; /* as the member is, and with the item */
    ShopCard *card = gShopCards;
    s32 i;
    SaveMember *source = gMembers;
    s32 k;
    s32 index;
    s32 category;
    s32 selected;
    s32 member;
    s32 before;
    s32 after;

    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    ShopCardsStep();
    for (i = 0; i < gMenuMemberCount; card++, i++) {
        sprite.p.x = card->x;
        member = gMenuMembers[i];
        sprite.tlist = &msgFaceTexList;
        sprite.p.y = card->y;
        sprite.tanim = &anim;
        anim.texid = i;
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
        if (gShopScreen & 0xFF) {
            sprite.tlist = &gMenuTexList;
            sprite.tanim = gMenuNumberAnim;
            if ((gShopScreen & 0xF00) == 0x100) {
                category = gShopCursor.category;
                selected = gShopCursor.selected;
            } else {
                category = gShopCursor.sellCategory;
                selected = gShopCursor.sellSelected;
            }
            index = (category << 8) + selected;
            if (ItemCanMemberUse(member, gMenuItemLists[index]) != 0) {
                source = &gMembers[member];
                (*(s32 (**)(void *, void *, s32))memcpySlot)(&copies[0], source, sizeof(SaveMember));
                (*(s32 (**)(void *, void *, s32))memcpySlot)(&copies[1], source, sizeof(SaveMember));
                MemberRecalcStats(&copies[0], 0, 0, 0, 3);
                MemberRecalcStats(&copies[1], 0, 0, 0, 3);
                MemberEquip(&copies[0], -1, 0, 3);
                MemberEquip(&copies[1], -1, *(s16 *)&gMenuItemLists[index], 0);
                for (k = 0; k < 4; k++) {
                    switch (k) {
                    case 0:
                        before = copies[0].ofe;
                        after = copies[1].ofe;
                        break;
                    case 1:
                        before = copies[0].def;
                        after = copies[1].def;
                        break;
                    case 2:
                        before = copies[0].act;
                        after = copies[1].act;
                        break;
                    case 3:
                        before = copies[0].mov;
                        after = copies[1].mov;
                        break;
                    }
                    if (after != before) {
                        if (after < before) {
                            sprite.p.y = card->y - __builtin_fabsf((gMenuFrame + k * 4) % 24 - 12.0f);
                            DrawSprite2D(&sprite, 25, -15.0f, 0x22);
                        } else {
                            sprite.p.y = card->y - __builtin_fabsf((gMenuFrame + k * 4) % 24 - 12.0f);
                            DrawSprite2D(&sprite, 26, -15.0f, 0x22);
                        }
                    }
                    sprite.p.x += 24.0f;
                }
            }
        }
    }
}
