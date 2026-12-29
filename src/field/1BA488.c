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
    Skill skill[6];
} Row;

typedef struct {
    s8 unk0;
    s8 icon;
    u8 unk2[0x12];
    s16 cost;
    u8 unk16[0x22];
    s16 amount[0x1A];
} SkillInfo;

typedef struct {
    f32 x;
    f32 y;
    u16 frame;
} RowPos;

extern Row *gMemberSkillTable; /* by member, after a header of the same size */
extern SkillInfo *gSkillTable;
extern NJS_TEXANIM gMenuItemNameAnim[];
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXANIM gMenuSkillIconAnim[];
extern NJS_TEXANIM gMenuSmallLabelAnim[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern u16 gMenuPage;
extern s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
extern f32 WornItemCostRate(s32 member, s32 arg);
extern s32 MenuDrawNumber(s32 value, f32 pri, NJS_SPRITE *sprite, s32 arg2, u8 digits);
extern void MenuDrawNumberEx(NJS_SPRITE *sprite, Number *number);

/* one of a member's skills: name, icon, level, cost and what the next level costs */
void MenuDrawMemberSkillRow(RowPos *pos, s32 member, s32 slot) {
    NJS_SPRITE sprite;
    Number number;
    Row *row = gMemberSkillTable;
    SkillInfo *info = gSkillTable;
    s32 i;

    row += member + 1;
    number.padding = 1;
    number.wide = 1;
    number.pri = -16.0f;
    number.color = 0;
    number.suffix = 0;
    if (row->skill[slot].kind == 0) {
        return;
    }
    if (ScriptVarCompare(1, 8, row->skill[slot].flag, 4) != 0) {
        return;
    }
    info += row->skill[slot].kind;
    sprite.ang = 0;
    sprite.sy = sprite.sx = 1.0f;
    sprite.p.z = 0.0f;
    sprite.tlist = &gMenuTextTexList;
    sprite.p.x = pos->x + 24.0f;
    sprite.tanim = gMenuItemNameAnim;
    sprite.p.y = pos->y;
    gMenuItemNameAnim[1].texid = pos->frame;
    DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuSkillIconAnim;
    sprite.p.x = pos->x;
    sprite.p.y = pos->y;
    DrawSprite2D(&sprite, info->icon, -16.0f, 0x22);
    sprite.tanim = gMenuSmallLabelAnim;
    if (row->skill[slot].level != 0) {
        sprite.p.x = pos->x + 24.0f;
        sprite.p.y = pos->y + 24.0f;
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
        sprite.p.x = (pos->x + 24.0f) + 48.0f;
        sprite.p.y = pos->y + 24.0f;
        if (row->skill[slot].level != 5) {
            for (i = 0; i < row->skill[slot].level; i++) {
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
    if ((gMenuPage & 0xF000) != 0x4000) {
        MenuDrawNumber((s32) floorf((info->cost * WornItemCostRate(member, 1)) + 0.001f), -16.0f, &sprite, 1, 2);
    } else {
        MenuDrawNumber(info->cost, -16.0f, &sprite, 1, 2);
    }
    if (row->skill[slot].level != 5) {
        sprite.p.x = pos->x + 216.0f;
        sprite.p.y = pos->y + 24.0f;
        number.value = info->amount[row->skill[slot].level];
        number.digits = 4;
        number.color = 1;
        MenuDrawNumberEx(&sprite, &number);
    }
}
