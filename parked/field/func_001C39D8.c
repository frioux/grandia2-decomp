/* Score 1905, same size: two loads of the list and line come out in the other order, and two spill slots are swapped. */
#include "common.h"
#include "field_draw.h"
#include "field_shop.h"

/* a party member's record, as far as the shop compares it */
typedef struct {
    u8 unk0[0x34];
    s16 stats[4];
    u8 unk3C[0x30];
} Chara;

/* where one member's figure stands */
typedef struct {
    s32 unk0;
    s32 unk4;
    f32 x;
    f32 y;
    s32 unk10;
    s32 unk14;
} MemberSlot;

#define sysMemcpy ((void *(*)(void *, void *, s32))*(s32 *)0x1019A0)

extern NJS_TEXANIM D_00242870;
extern NJS_TEXANIM D_002410E0[];
extern NJS_TEXLIST D_002397B8;
extern NJS_TEXLIST D_002397D0;
extern MemberSlot *D_00246BC0;
extern s32 D_0023739C;
extern s32 D_002373A0[];
extern s32 D_002378C0;
extern s32 D_00239830;
extern Chara *D_0023A360;
extern s32 *D_00246C0C;
extern void func_001C3980(void);
extern s32 func_001C8838(s32 member, s32 item);
extern void func_001C8998(Chara *chara, s32 slot, s32 item, s32 arg3);
extern void func_001C9288(Chara *chara, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

static inline s32 ItemIndex(s32 category, s32 selected) {
    return (category << 8) + selected;
}

static inline s32 OtherIndex(s32 selected, s32 category) {
    return (category << 8) + selected;
}

/* each member's figure and, for one who can use the item, what it changes */
void func_001C39D8(void) {
    NJS_SPRITE sprite;
    NJS_TEXANIM anim = D_00242870;
    Chara chara[2];
    MemberSlot *slot = D_00246BC0;
    s32 i;
    s32 k;
    s32 index;
    s32 member;
    s32 before;
    s32 after;

    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    func_001C3980();
    for (i = 0; i < D_0023739C; i++, slot++) {
        sprite.p.x = slot->x;
        member = D_002373A0[i];
        sprite.tlist = &D_002397B8;
        sprite.p.y = slot->y;
        sprite.tanim = &anim;
        anim.texid = i;
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
        if (D_00239830 & 0xFF) {
            sprite.tlist = &D_002397D0;
            sprite.tanim = D_002410E0;
            if ((D_00239830 & 0xF00) == 0x100) {
                index = D_00246BC8.selected;
                index += D_00246BC8.category << 8;
            } else {
                index = D_00246BC8.sellSelected;
                index += D_00246BC8.sellCategory << 8;
            }
            if (func_001C8838(member, D_00246C0C[index]) != 0) {
                Chara *source = &D_0023A360[member];

                sysMemcpy(&chara[0], source, 0x6C);
                sysMemcpy(&chara[1], source, 0x6C);
                func_001C9288(&chara[0], 0, 0, 0, 3);
                func_001C9288(&chara[1], 0, 0, 0, 3);
                func_001C8998(&chara[0], -1, 0, 3);
                func_001C8998(&chara[1], -1, *(s16 *)&D_00246C0C[index], 0);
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
                            sprite.p.y = slot->y - __builtin_fabsf((D_002378C0 + k * 4) % 24 - 12.0f);
                            DrawSprite2D(&sprite, 25, -15.0f, 0x22);
                        } else {
                            sprite.p.y = slot->y - __builtin_fabsf((D_002378C0 + k * 4) % 24 - 12.0f);
                            DrawSprite2D(&sprite, 26, -15.0f, 0x22);
                        }
                    }
                    sprite.p.x += 24.0f;
                }
            }
        }
    }
}
