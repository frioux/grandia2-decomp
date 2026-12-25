/* Score 390-450: the address of the icon table is formed and stored earlier on the disc; the multiply uses v1. */
#include "common.h"
#include "field_draw.h"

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

#define sysMemcpy (((void *(**)(void *, void *, s32))0x1019A0)[0])

extern Member *D_0023A360;
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXANIM D_002410E0[];
extern void func_001C9288(Member *member, s32 a, s32 b, s32 c, s32 d);
extern void func_001BE7E0(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);

/* a member's three current/maximum pairs */
void func_001B97F0(s32 index, f32 x, f32 y) {
    Member member;
    NJS_SPRITE sprite;

//P
    sprite.tlist = &D_002397D0;
    sprite.tanim = D_002410E0;
    sprite.ang = 0;
    sprite.sy = sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
//E
//{
    sysMemcpy(&member, &D_0023A360[index], sizeof(Member));
//|
    sysMemcpy(&member, D_0023A360 + index, sizeof(Member));
//|
    {
        Member *m = D_0023A360;
        m += index;
        sysMemcpy(&member, m, sizeof(Member));
    }
//}
    func_001C9288(&member, 0, 0, 0, 3);
    sprite.p.x = x;
    sprite.p.y = y;
    DrawSprite2D(&sprite, 13, -16.0f, 0x22);
    sprite.p.x += 36.0f;
    func_001BE7E0(member.hpMax, &sprite, -16.0f, 1, 4);
    DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    sprite.p.x += 12.0f;
    func_001BE7E0(member.hp, &sprite, -16.0f, 1, 4);
    sprite.p.x = x;
    sprite.p.y = y + 24.0f;
    DrawSprite2D(&sprite, 14, -16.0f, 0x22);
    sprite.p.x += 36.0f;
    func_001BE7E0(member.mpMax, &sprite, -16.0f, 1, 4);
    DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    sprite.p.x += 12.0f;
    func_001BE7E0(member.mp, &sprite, -16.0f, 1, 4);
    sprite.p.x = x;
    sprite.p.y = y + 48.0f;
    DrawSprite2D(&sprite, 15, -16.0f, 0x22);
    sprite.p.x += 36.0f;
    func_001BE7E0(member.spMax, &sprite, -16.0f, 1, 4);
    DrawSprite2D(&sprite, 12, -16.0f, 0x22);
    sprite.p.x += 12.0f;
    func_001BE7E0(member.sp, &sprite, -16.0f, 1, 4);
}
