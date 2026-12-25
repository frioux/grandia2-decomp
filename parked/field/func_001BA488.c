/* Score 1390, same size: the order of the first sprite's set-up, and a copy of the skill pointer before the first test. */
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
    s32 value;
    s32 digits;
    s32 padding;
    f32 pri;
    s32 color;
    s32 wide;
    s32 suffix;
} Number;
typedef struct  {
    s8 kind; 
    s8 level;
    u16 flag;
} Skill;
typedef struct  {
    u8 unk0[0x18];
    Skill skills[1];
} SkillSet;
typedef struct  {
    s8 unk0;
    s8 icon;
    u8 unk2[0x12];
    s16 cost;
    u8 unk16[0x22];
    s16 amount[0x1A];
} SkillInfo;
typedef struct  {
    u8 header[0x18];
    s8 sets[1][24];
} SkillBlock;
typedef struct  {
    f32 x;
    f32 y;
    u16 frame;
} RowPos;
extern s8 *D_0023A380;
extern SkillInfo *D_0023A37C;
extern NJS_TEXANIM D_00237A60[];
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXLIST D_002397D8;
extern NJS_TEXANIM D_00241FA8[];
extern NJS_TEXANIM D_002414A8[];
extern NJS_TEXANIM D_002410E0[];
extern u16 D_002397EC;
extern s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
extern f32 func_001CA070(s32 member, s32 arg);
extern s32 func_001BE7E0(s32 value, f32 pri, NJS_SPRITE *sprite, s32 arg2, u8 digits);
extern void func_001BE838(NJS_SPRITE *sprite, Number *number);

static inline void SetSprite(NJS_SPRITE *sprite, NJS_TEXLIST *tlist, NJS_TEXANIM *tanim, f32 x, f32 y) {
    sprite->p.x = x;
    sprite->p.y = y;
    sprite->p.z = 0.0f;
    sprite->sx = 1.0f;
    sprite->sy = 1.0f;
    sprite->ang = 0;
    sprite->tlist = tlist;
    sprite->tanim = tanim;
}

static inline void SetSpriteAt(NJS_SPRITE *sprite, f32 x, f32 y, NJS_TEXLIST *tlist, NJS_TEXANIM *tanim) {
    sprite->sx = sprite->sy = 1.0f;
    sprite->p.x = x;
    sprite->p.y = y;
    sprite->p.z = 0.0f;
    sprite->ang = 0;
    sprite->tlist = tlist;
    sprite->tanim = tanim;
}

void func_001BA488(RowPos *pos, s32 member, s32 slot) {
    NJS_SPRITE sprite;
    Number number;
    Skill *set;
    Skill *skill;
    SkillInfo *info;
    s32 i;
    set = (Skill *)D_0023A380;
    set = (Skill *)((s8 *)set + ((member * 24) + 0x18));
    info = D_0023A37C;
    number.padding = 1;
    number.wide = 1;
    number.pri = -16.0f;
    number.color = 0;
    number.suffix = 0;
    skill = &set[slot];
    if ((skill->kind == 0) || (
ScriptVarCompare(1, 8, skill->flag, 4) != 0
)) {
        return;
    }
    info += skill->kind;
    sprite.tlist = &D_002397D8;
    sprite.sy = 1.0f;
    sprite.ang = 0;
    sprite.p.z = 0.0f;
    sprite.p.x = pos->x + 24.0f;
    sprite.sx = 1.0f;
    sprite.tanim = D_00237A60;
    D_00237A60[1].texid = pos->frame;
    sprite.p.y = pos->y;
    DrawSprite2D(&sprite, 1, -16.0f, 0x22);
    sprite.tlist = &D_002397D0;
    sprite.p.x = pos->x;
    sprite.tanim = D_00241FA8;
    sprite.p.y = pos->y;
    DrawSprite2D(&sprite, info->icon, -16.0f, 0x22);
    sprite.tanim = D_002414A8;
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
    sprite.tanim = D_002410E0;
    sprite.p.x = pos->x + 240.0f;
    sprite.p.y = pos->y;
    if ((D_002397EC & 0xF000) == 0x4000) {
        func_001BE7E0((s32) (*((f32 (**)(f32)) 0x10193C))(
(info->cost * func_001CA070(member, 1)) + 0.001f
), -16.0f, &sprite, 1, 2);
    } else {
        func_001BE7E0(info->cost, -16.0f, &sprite, 1, 2);
    }
    if (set[slot].level != 5) {
        sprite.p.x = pos->x + 216.0f;
        sprite.p.y = pos->y + 24.0f;
        number.value = info->amount[set[slot].level];
        number.digits = 4;
        number.color = 1;
        func_001BE838(&sprite, &number);
    }
}
