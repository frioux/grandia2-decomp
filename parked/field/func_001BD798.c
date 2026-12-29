/* Score 3145: 6 instructions shorter than the disc. */
#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u8 unk0[0x1E];
    s16 hp;
    u8 unk20[2];
    s16 mp;
    u8 unk24[2];
    s16 sp;
    u8 unk28[0x3F];
    u8 status;
    u8 unk68[4];
} Chara;

typedef struct {
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    u32 color[4];
} Gradient;

typedef struct {
    u8 unk0[0x10];
    f32 x;
    f32 y;
    u8 unk18[8];
} Panel;

typedef struct {
    u8 unk0[0x19];
    s8 flash;
    u8 unk1A[2];
} Record;

typedef struct {
    u16 flags;
    u8 unk2[0xE];
    Record records[1];
} Party;

typedef struct {
    f32 a;
    f32 r;
    f32 g;
    f32 b;
} Argb;

inline static void InitPoly(NJS_POINT2COL *poly, void *p, void *col, void *tex) {
    poly->p = p;
    poly->col = col;
    poly->tex = tex;
    poly->num = 4;
}
extern NJS_TEXANIM D_00240F80;
extern Panel gMenuMemberPanels[];
extern NJS_TEXLIST msgFaceTexList;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM gMenuElementIconAnim[];
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern Chara *gMembers;
extern Party *gMenuPartyChanges;
extern volatile s32 gMenuFrame;
extern s32 EvtScnrFlagGet(s32 flag);
extern u32 ColorFromHue(f32 hue);
extern void MenuDrawGradientBox(Gradient *gradient);
extern void MenuDrawNumber(s32 value, f32 pri, NJS_SPRITE *sprite, s32 arg2, u8 digits);
extern void MemberRecalcStats(Chara *chara, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void MenuDrawMemberPanels(void) {
    Chara chara;
    NJS_SPRITE sprite;
    NJS_TEXANIM anim = D_00240F80;
    NJS_POINT2 points[4];
    s32 tex[4];
    NJS_POINT2COL poly;
    u32 colors[4];
    Gradient gradient;
    Argb material;
    Panel *panel;
    s32 i;
    s32 index;
    s32 member;
    Record *record;
    InitPoly(&poly, points, colors, tex);
    panel = gMenuMemberPanels;
    material.b = (material.g = (material.r = (material.a = 1.0f)));
    (*(void (**)(Argb *))njSetConstantMaterialSlot)(&material);
    sprite.tlist = &gMenuTexList;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    for (i = 0, index = 0; i < gMenuMemberCount; i++, index++, panel++) {
        member = gMenuMembers[index];
        ((s32 (*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))(&chara, &gMembers[member], 0x6C);
        MemberRecalcStats(&chara, 0, 0, 0, 3);
        sprite.tlist = &msgFaceTexList;
        sprite.tanim = &anim;
        sprite.p.x = panel->x + 0.0f;
        sprite.p.y = panel->y + 4.0f;
        if (EvtScnrFlagGet(0x8DF) != 0) {
            anim.texid = 0;
        } else {
            anim.texid = index;
        }
        DrawSprite2D(&sprite, 0, -16.0f, 0x22);
        record = gMenuPartyChanges->records;
        record += member;
        if ((gMenuPartyChanges->flags >> member) & 1) {
            record->flash = 15;
        }
        if (record->flash > 0) {
            gradient.x = sprite.p.x;
            gradient.y = sprite.p.y;
            gradient.width = (gradient.height = 64.0f);
            gradient.color[0] = ColorFromHue((((gMenuFrame + (0 * 0x20)) % 2) * 0.5f) * 65536.0f) & 0x80FFFFFF;
            gradient.color[1] = ColorFromHue((((gMenuFrame + (1 * 0x20)) % 2) * 0.5f) * 65536.0f) & 0x80FFFFFF;
            gradient.color[2] = ColorFromHue((((gMenuFrame + (2 * 0x20)) % 2) * 0.5f) * 65536.0f) & 0x80FFFFFF;
            gradient.color[3] = ColorFromHue((((gMenuFrame + (3 * 0x20)) % 2) * 0.5f) * 65536.0f) & 0x80FFFFFF;
            MenuDrawGradientBox(&gradient);
            record->flash--;
        }
        sprite.p.x = panel->x + 64.0f;
        sprite.p.y = panel->y + 0.0f;
        sprite.tanim = gMenuDigitAnim;
        sprite.tlist = &gMenuTexList;
        DrawSprite2D(&sprite, 13, -16.0f, 0x22);
        sprite.p.x += 32.0f;
        MenuDrawNumber(chara.hp, -16.0f, &sprite, 1, 4);
        sprite.p.x = panel->x + 64.0f;
        sprite.p.y = panel->y + 24.0f;
        DrawSprite2D(&sprite, 14, -16.0f, 0x22);
        sprite.p.x += 32.0f;
        MenuDrawNumber(chara.mp, -16.0f, &sprite, 1, 4);
        sprite.p.x = panel->x + 64.0f;
        sprite.p.y = panel->y + 48.0f;
        DrawSprite2D(&sprite, 15, -16.0f, 0x22);
        sprite.p.x += 32.0f;
        MenuDrawNumber(chara.sp, -16.0f, &sprite, 1, 4);
        sprite.p.x = panel->x + 4.0f;
        sprite.p.y = panel->y + 72.0f;
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuElementIconAnim;
        if (chara.status & 0x80) {
            sprite.p.x += 24.0f;
            DrawSprite2D(&sprite, 7, -16.0f, 0x22);
        } else {
            do {
            }
            while (0);
            if (chara.status & 0x10) {
                DrawSprite2D(&sprite, 4, -16.0f, 0x22);
            } else
                if (chara.status & 1) {
                DrawSprite2D(&sprite, 0, -16.0f, 0x22);
            }
            sprite.p.x += 24.0f;
            if (chara.status & 0x20) {
                DrawSprite2D(&sprite, 5, -16.0f, 0x22);
            }
            sprite.p.x += 24.0f;
            if (chara.status & 0x40) {
                DrawSprite2D(&sprite, 6, -16.0f, 0x22);
            }
        }
    }
}
