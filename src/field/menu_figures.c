/* A member's figures and ailments, as the menu pages show them. */
#include "common.h"
#include "field_draw.h"
#include "slots.h"
#include "field_save.h"
#include "field_msg.h"
#include "field_menu.h"
#include "field_member.h"

/* the scrolling picture behind the menu (Ninja's NJS_SCROLL) */
typedef struct {
    s16 celps;
    s16 lpx;
    s16 lpy;
    s16 mpx;
    s16 mpy;
    u8 unkA[0x2];
    NJS_TEXLIST *tlist;
    s32 *uv;
    f32 x;
    f32 y;
    s32 unk1C;
    s32 unk20;
    f32 pri;
    s16 map;
    u8 unk2A[0x2];
    f32 spx;
    f32 spy;
    u8 unk34[0x8];
    s16 ang;
    u8 unk3E[0x2];
    f32 cx;
    f32 cy;
    u8 unk48[0x10];
    s32 attr;
    u8 unk5C[0x14];
    u8 color[4];
} MenuScroll;

typedef struct {
    MenuWindow window[2];
} TotalsWindows;

typedef struct {
    NJS_TEXANIM anim[3];
} Anims;

typedef struct {
    NJS_TEXANIM anim[2];
} SpeakerAnims;

typedef struct {
    f32 a;
    f32 r;
    f32 g;
    f32 b;
} Argb;

typedef struct {
    NJS_TEXANIM anim[2];
} FaceAnims;

extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMenuNumberAnim[];
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern void MemberRecalcStats(SaveMember *member, s32 a, s32 b, s32 c, s32 d);
extern NJS_TEXANIM gMenuMemberStatAnim;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM gMenuElementIconAnim[];

/* a member's HP, MP and SP, current of most */
void MenuDrawMemberLevel(s32 index, f32 x, f32 y) {
    SaveMember member;
    NJS_SPRITE sprite;

    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuNumberAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    sysMemcpy(&member, &gMembers[index], sizeof(SaveMember));
    MemberRecalcStats(&member, 0, 0, 0, 3);
    sprite.p.x = x;
    sprite.p.y = y;
    DrawSprite2D(&sprite, 13, -16.0f, 0x22);
    sprite.p.x += 36.0f;
    MenuDrawNumber(member.hp, &sprite, -16.0f, 1, 4);
    DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    sprite.p.x += 12.0f;
    MenuDrawNumber(member.maxHp, &sprite, -16.0f, 1, 4);
    sprite.p.x = x;
    sprite.p.y = y + 24.0f;
    DrawSprite2D(&sprite, 14, -16.0f, 0x22);
    sprite.p.x += 36.0f;
    MenuDrawNumber(member.mp, &sprite, -16.0f, 1, 4);
    DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    sprite.p.x += 12.0f;
    MenuDrawNumber(member.maxMp, &sprite, -16.0f, 1, 4);
    sprite.p.x = x;
    sprite.p.y = y + 48.0f;
    DrawSprite2D(&sprite, 15, -16.0f, 0x22);
    sprite.p.x += 36.0f;
    MenuDrawNumber(member.sp, &sprite, -16.0f, 1, 4);
    DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    sprite.p.x += 12.0f;
    MenuDrawNumber(member.maxSp, &sprite, -16.0f, 1, 4);
}

/* one of the six figures' labels and values, two columns of three */
void MenuDrawMemberStat(s32 index, s32 label, f32 x, f32 y) {
    SaveMember member;
    SaveMember *source;
    NJS_SPRITE sprite;
    NJS_TEXANIM anim = gMenuMemberStatAnim;
    s32 column;
    s32 row;
    sprite.ang = 0;
    source = &gMembers[index];
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    sysMemcpy(&member, source, sizeof(SaveMember));
    MemberRecalcStats(&member, 0, 0, 0, 3);
    anim.texid = label;
    for (column = 0; column < 2; column++) {
        for (row = 0; row < 3; row++) {
            sprite.tlist = &gMenuTextTexList;
            sprite.p.x = (x + 16.0f) + (column * 112);
            sprite.tanim = &anim;
            sprite.p.y = y + (row * 24);
            DrawSprite2D(&sprite, 0, -16.0f, 0x22);
            anim.texid++;
            sprite.tlist = &gMenuTexList;
            sprite.tanim = gMenuNumberAnim;
            sprite.p.x += 56.0f;
            switch (row + (column * 3)) {
                case 0:
                    MenuDrawNumber(member.str, &sprite, -16.0f, 1, 3);
                    break;
                case 1:
                    MenuDrawNumber(member.agi, &sprite, -16.0f, 1, 3);
                    break;
                case 2:
                    MenuDrawNumber(member.mgp, &sprite, -16.0f, 1, 3);
                    break;
                case 3:
                    MenuDrawNumber(member.sta, &sprite, -16.0f, 1, 3);
                    break;
                case 4:
                    MenuDrawNumber(member.run, &sprite, -16.0f, 1, 3);
                    break;
                case 5:
                    MenuDrawNumber(member.mrg, &sprite, -16.0f, 1, 3);
                    break;
            }
        }
    }
}

/* the icons of a member's ailments */
void MenuDrawMemberAilments(SaveMember *member, f32 x, f32 y) {
    NJS_SPRITE sprite;
    u16 bits;

    sprite.p.x = x;
    sprite.p.x = sprite.p.x + 12.0f;
    sprite.p.y = y + 6.0f;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuNumberAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    DrawSprite2D(&sprite, 20, -16.0f, 0x22);
    sprite.p.y = sprite.p.y - 6.0f + 24.0f;
    if (member->status == 0) {
        DrawSprite2D(&sprite, 21, -16.0f, 0x22);
        return;
    }
    sprite.tanim = gMenuElementIconAnim;
    if (member->status & 0x80) {
        DrawSprite2D(&sprite, 7, -16.0f, 0x22);
        return;
    }
    bits = member->status & 0x10;
    if (bits) {
        DrawSprite2D(&sprite, 4, -16.0f, 0x22);
    } else if (member->status & 1) {
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
    }
    sprite.p.x += 28.0f;
    if (member->status & 0x20) {
        DrawSprite2D(&sprite, 5, -16.0f, 0x22);
    }
    sprite.p.x += 28.0f;
    if (member->status & 0x40) {
        DrawSprite2D(&sprite, 6, -16.0f, 0x22);
    }
}

#define ABS(x) ((x) < 0 ? -(x) : (x))

typedef struct {
    u8 unk0[0x59];
    s8 resist[5];
    u8 elements;
} Fighter;

typedef struct {
    s8 icon[5];
} ResistOrder;

extern ResistOrder gMenuResistIconOrder;
extern NJS_TEXANIM gMenuSkillIconAnim[];
extern NJS_TEXANIM gMenuSmallLabelAnim[];
extern NJS_TEXANIM gMenuSmallDigitAnim[];

/* a row of seven element icons and, under it, five signed resistances */
void MenuDrawMemberElements(Fighter *fighter, f32 x, f32 y) {
    NJS_SPRITE sprite;
    ResistOrder order = gMenuResistIconOrder;
    s8 *icon;
    s32 i;

    sprite.tlist = &gMenuTexList;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.tanim = gMenuElementIconAnim;
    sprite.ang = 0;
    sprite.p.z = 0.0f;
    for (i = 0; i < 7; i++) {
        sprite.p.x = (x + (i * 36)) + 12.0f;
        sprite.p.y = y;
        if ((fighter->elements >> i) & 1) {
            DrawSprite2D(&sprite, i, MENU_SPRITE_PRI, MENU_SPRITE_ATTR);
        } else {
            sprite.p.x += 4.0f;
            sprite.p.y = y + 4.0f;
            DrawSprite2D(&sprite, i + 8, MENU_SPRITE_PRI, MENU_SPRITE_ATTR);
        }
    }
    for (i = 0; i < 5; i++) {
        sprite.tanim = gMenuSkillIconAnim;
        icon = &order.icon[i];
        sprite.p.y = y + 24.0f;
        sprite.p.x = ((x + (i * 48)) + 8.0f) + 12.0f;
        if (fighter->resist[i] == 0) {
            SCHED_BARRIER();
            DrawSprite2D(&sprite, *icon + 17, MENU_SPRITE_PRI, MENU_SPRITE_ATTR);
        } else {
            SCHED_BARRIER();
            DrawSprite2D(&sprite, *icon, MENU_SPRITE_PRI, MENU_SPRITE_ATTR);
            sprite.p.x += 24.0f;
            if (ABS(fighter->resist[i]) >= 10) {
                SCHED_BARRIER();
                sprite.tanim = gMenuSmallLabelAnim;
                sprite.p.y += 6.0f;
                DrawSprite2D(&sprite, 1, MENU_SPRITE_PRI, MENU_SPRITE_ATTR);
            } else {
                SCHED_BARRIER();
                sprite.tanim = gMenuSmallDigitAnim;
                sprite.p.y += 6.0f;
                MenuDrawNumber(ABS(fighter->resist[i]), &sprite, MENU_SPRITE_PRI, 1, 1);
            }
        }
    }
}
