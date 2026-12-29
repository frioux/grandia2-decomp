/* Score 1350: right length; registers, operands or order differ. */
#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    s32 value;
    s32 digits;
    s32 padding;
    f32 pri;
    s32 color;
    s32 wide;
    s32 suffix;
} Number;

typedef struct {
    s8 kind;
    s8 level;
    u16 flag;
} Skill;

typedef struct {
    u8 unk0[0x18];
    Skill skills[1];
} SkillSet;

typedef struct {
    s8 unk0;
    s8 icon;
    u8 unk2[0x12];
    s16 cost;
    u8 unk16[0x22];
    s16 amount[0x1A];
} SkillInfo;

typedef struct {
    u8 header[0x18];
    s8 sets[1][24];
} SkillBlock;

typedef struct {
    f32 x;
    f32 y;
    u16 frame;
} RowPos;

extern s8 *gMemberSkillTable;
extern SkillInfo *gSkillTable;
extern NJS_TEXANIM gMenuItemNameAnim[];
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM D_00241FA8[];
extern NJS_TEXANIM gMenuSmallLabelAnim[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern u16 gMenuPage;
extern s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
extern f32 WornItemCostRate(s32 member, s32 arg);
extern s32 MenuDrawNumber(s32 value, f32 pri, NJS_SPRITE *sprite, s32 arg2, u8 digits);
extern void MenuDrawNumberEx(NJS_SPRITE *sprite, Number *number);

inline static void SetSprite(NJS_SPRITE *sprite, NJS_TEXLIST *tlist, NJS_TEXANIM *tanim, f32 x, f32 y) {
    sprite->p.x = x;
    sprite->p.y = y;
    sprite->p.z = 0.0f;
    sprite->sx = 1.0f;
    sprite->sy = 1.0f;
    sprite->ang = 0;
    sprite->tlist = tlist;
    sprite->tanim = tanim;
}

inline static void SetSpriteAt(NJS_SPRITE *sprite, f32 x, f32 y, NJS_TEXLIST *tlist, NJS_TEXANIM *tanim) {
    sprite->sx = (sprite->sy = 1.0f);
    sprite->p.x = x;
    sprite->p.y = y;
    sprite->p.z = 0.0f;
    sprite->ang = 0;
    sprite->tlist = tlist;
    sprite->tanim = tanim;
}

void MenuDrawMemberSkillRow(RowPos *pos, s32 member, s32 slot) {
    NJS_SPRITE sprite;
    Number number;
    Skill *set;
    Skill *skill;
    SkillInfo *info;
    s32 i;
    set = (Skill *) gMemberSkillTable;
    set = (Skill *) (((s8 *) set) + ((member * 24) + 0x18));
    info = gSkillTable;
    number.padding = 1;
    number.wide = 1;
    number.pri = -16.0f;
    number.color = 0;
    number.suffix = 0;
    skill = &set[slot];
    if ((skill->kind == 0) || (ScriptVarCompare(1, 8, skill->flag, 4) != 0)) {
        return;
    }
    do {
    }
    while (0);
    info += skill->kind;
    sprite.tlist = &gMenuTextTexList;
    sprite.sy = 1.0f;
    sprite.ang = 0;
    sprite.p.z = 0.0f;
    sprite.p.x = pos->x + 24.0f;
    sprite.sx = 1.0f;
    sprite.tanim = gMenuItemNameAnim;
    gMenuItemNameAnim[1].texid = pos->frame;
    sprite.p.y = pos->y;
    DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    sprite.tlist = &gMenuTexList;
    sprite.p.x = pos->x;
    sprite.tanim = D_00241FA8;
    sprite.p.y = pos->y;
    DrawSprite2D(&sprite, info->icon, -16.0f, 0x22);
    sprite.tanim = gMenuSmallLabelAnim;
    if (skill->level != 0) {
        sprite.p.x = pos->x + 24.0f;
        sprite.p.y = pos->y + 24.0f;
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
        sprite.p.x = (pos->x + 24.0f) + 48.0f;
        sprite.p.y = pos->y + 24.0f;
        if (skill->level != 5) {
            for (i = 0; i < set[slot].level; i++) {
                DrawSprite2D(&sprite, 1, -16.0f, 0x22);
                sprite.p.x += 16.0f;
            }
        } else {
            DrawSprite2D(&sprite, 2, -16.0f, 0x22);
        }
    }
    sprite.tanim = gMenuDigitAnim;
    sprite.p.x = pos->x + 240.0f;
    sprite.p.y = pos->y;
    if ((gMenuPage & 0xF000) == 0x4000) {
        MenuDrawNumber((s32) floorf((info->cost * WornItemCostRate(member, 1)) + 0.001f), -16.0f, &sprite, 1, 2);
    } else {
        MenuDrawNumber(info->cost, -16.0f, &sprite, 1, 2);
    }
    if (set[slot].level != 5) {
        sprite.p.x = pos->x + 216.0f;
        sprite.p.y = pos->y + 24.0f;
        number.value = info->amount[set[slot].level];
        number.digits = 4;
        number.color = 1;
        MenuDrawNumberEx(&sprite, &number);
    }
}
