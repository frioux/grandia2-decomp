/* Score 111: right length; registers, operands or order differ. */
/* Score about 110: the order of the sprite set-up stores before the first draw. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    u8 unk0[0x44];
    s32 unk44;
    u8 unk48[8];
} Item;

typedef struct {
    u8 unk0[0x4D];
    s8 equipped[6];
    s8 slot[0x19];
} Member;

typedef struct {
    u8 unk0[0x1A];
    u8 table;
    u8 unk1B;
} Skill;

typedef struct {
    s8 effect[24];
} SkillTable;

typedef struct {
    u8 unk0[0x13];
    u8 icon;
    u8 unk14[0x54];
} Effect;

typedef struct {
    f32 x;
    f32 y;
    u16 texid;
} Row;

extern Member *D_0023A360;
extern Item *D_0023A368;
extern SkillTable *D_0023A378;
extern Effect *D_0023A384;
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXLIST D_002397D8;
extern NJS_TEXANIM D_00237A60[];
extern NJS_TEXANIM D_00242178;

void func_001BA838(Row *row, s32 member, s32 slot) {
    NJS_SPRITE sprite;
    Member *m = &D_0023A360[member];
    Item *items = D_0023A368;
    SkillTable *tables = D_0023A378;
    Effect *effect = D_0023A384;
    u8 *data = (u8 *)items;

    items = &items[m->equipped[slot]];
    if (items->unk44 != 0xFFFFFFFF) {
        Skill *skill = (Skill *)(data + items->unk44);

        tables = &tables[skill->table];
        effect = &effect[tables->effect[m->slot[slot] * 4]];
    }
    D_00237A60[1].texid = row->texid;
    //P
    sprite.p.y = row->y;
    sprite.tlist = &D_002397D8;
    sprite.p.x = row->x + 24.0f;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    sprite.ang = 0;
    sprite.tanim = D_00237A60;
    //E
    DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    if (items->unk44 != 0xFFFFFFFF) {
        sprite.tlist = &D_002397D0;
        sprite.tanim = &D_00242178;
        sprite.p.x = row->x;
        sprite.p.y = row->y;
        DrawSprite2D(&sprite, effect->icon, -16.0f, 0x22);
    }
}
