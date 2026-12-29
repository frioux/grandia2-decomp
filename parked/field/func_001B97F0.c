/* Score 390: right length; registers, operands or order differ. */
#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x1C];
    s16 hp;
    s16 hpMax;
    s16 mp;
    s16 mpMax;
    s16 sp;
    s16 spMax;
    u8 unk28[0x44];
} Member;

#define sysMemcpy (((s32 (**)(void *, void *, s32))memcpySlot)[0])

extern Member *gMembers;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMenuDigitAnim[];
extern void MemberRecalcStats(Member *member, s32 a, s32 b, s32 c, s32 d);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);

/* a member's three current/maximum pairs */
void MenuDrawMemberLevel(s32 index, f32 x, f32 y) {
    Member member;
    NJS_SPRITE sprite;

    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuDigitAnim;
    sprite.p.z = 0.0f;
    sysMemcpy(&member, &gMembers[index], sizeof(Member));
    MemberRecalcStats(&member, 0, 0, 0, 3);
    sprite.p.x = x;
    sprite.p.y = y;
    DrawSprite2D(&sprite, 13, -16.0f, 0x22);
    sprite.p.x += 36.0f;
    MenuDrawNumber(member.hpMax, &sprite, -16.0f, 1, 4);
    DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    sprite.p.x += 12.0f;
    MenuDrawNumber(member.hp, &sprite, -16.0f, 1, 4);
    sprite.p.x = x;
    sprite.p.y = y + 24.0f;
    DrawSprite2D(&sprite, 14, -16.0f, 0x22);
    sprite.p.x += 36.0f;
    MenuDrawNumber(member.mpMax, &sprite, -16.0f, 1, 4);
    DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    sprite.p.x += 12.0f;
    MenuDrawNumber(member.mp, &sprite, -16.0f, 1, 4);
    sprite.p.x = x;
    sprite.p.y = y + 48.0f;
    DrawSprite2D(&sprite, 15, -16.0f, 0x22);
    sprite.p.x += 36.0f;
    MenuDrawNumber(member.spMax, &sprite, -16.0f, 1, 4);
    DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    sprite.p.x += 12.0f;
    MenuDrawNumber(member.sp, &sprite, -16.0f, 1, 4);
}
