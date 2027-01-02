/* Parked: score 290. Only the prologue differs: the disc keeps the lui of D_00240F80 in v0 and poly.num's
 * 4 in v1, and computes &tex into v1 after the 4 is stored; we get v0 and v1 the other way round.
 * The do/while(0) around poly.num = num is a scheduling lever, not believed to be original (without it
 * the best is 466, with num = 4 / poly.tex / anim / poly.col / poly.p / poly.num and i, index set in the for).
 * Ruled out, none better: all statement orders; num as s32/u32/u8/s16 or a plain 4; declaration
 * initialisers for anim and num; an inline InitPoly (worse: arguments are evaluated first); compiler
 * cc 991111; #pragma nosched (far worse); empty do/while(0) barriers (310); 9 min of permuter.
 * From the cc1 dumps: the store of num follows the anim copy in the source, and the 4 must be born
 * before that copy in sched1 while &tex is born after the store. */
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

extern NJS_TEXANIM D_00240F80;
extern Panel gMenuMemberPanels[];
extern NJS_TEXLIST msgFaceTexList;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMenuNumberAnim[];
extern NJS_TEXANIM gMenuElementIconAnim[];
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern Chara *gMembers;
extern Party *gMenuPartyChanges;
extern volatile s32 gMenuFrame;
extern s32 EvtScnrFlagGet(s32 flag);
extern u32 ColorFromHue(f32 hue);
extern void MenuDrawGradientBox(Gradient *gradient);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern void MemberRecalcStats(Chara *chara, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void MenuDrawMemberPanels(void) {
    Chara chara;
    NJS_SPRITE sprite;
    NJS_TEXANIM anim;
    NJS_POINT2COL poly;
    NJS_POINT2 points[4];
    u32 colors[4];
    s32 tex[4];
    Gradient gradient;
    Argb material;
    Panel *panel;
    s32 i;
    s32 index;
    f32 pri = -16.0f;
    s32 num;
    s32 member;
    Record *record;
    index = 0;
    i = 0;
    num = 4;
    anim = D_00240F80;
    do {
        poly.num = num;
    } while (0);
    poly.col = colors;
    poly.p = points;
    poly.tex = tex;
    panel = gMenuMemberPanels;
    material.a = 1.0f;
    material.r = (material.g = (material.b = 1.0f));
    (*(void (**)(Argb *))njSetConstantMaterialSlot)(&material);
    sprite.tlist = &gMenuTexList;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    for (; i < gMenuMemberCount; i++, index++, panel++) {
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
        DrawSprite2D(&sprite, 0, pri, 0x22);
        record = &gMenuPartyChanges->records[member];
        if ((gMenuPartyChanges->flags >> member) & 1) {
            record->flash = 15;
        }
        if (record->flash > 0) {
            gradient.x = sprite.p.x;
            gradient.y = sprite.p.y;
            gradient.width = 64.0f;
            gradient.height = 64.0f;
            gradient.color[0] = ColorFromHue((((gMenuFrame + (0 * 0x20)) % 2) * 0.5f) * 65536.0f) & 0x80FFFFFF;
            gradient.color[1] = ColorFromHue((((gMenuFrame + (1 * 0x20)) % 2) * 0.5f) * 65536.0f) & 0x80FFFFFF;
            gradient.color[2] = ColorFromHue((((gMenuFrame + (2 * 0x20)) % 2) * 0.5f) * 65536.0f) & 0x80FFFFFF;
            gradient.color[3] = ColorFromHue((((gMenuFrame + (3 * 0x20)) % 2) * 0.5f) * 65536.0f) & 0x80FFFFFF;
            MenuDrawGradientBox(&gradient);
            record->flash--;
        }
        sprite.p.x = panel->x + 64.0f;
        sprite.p.y = panel->y + 0.0f;
        sprite.tanim = gMenuNumberAnim;
        sprite.tlist = &gMenuTexList;
        DrawSprite2D(&sprite, 13, pri, 0x22);
        sprite.p.x += 32.0f;
        MenuDrawNumber(chara.hp, &sprite, pri, 1, 4);
        sprite.p.x = panel->x + 64.0f;
        sprite.p.y = panel->y + 24.0f;
        DrawSprite2D(&sprite, 14, pri, 0x22);
        sprite.p.x += 32.0f;
        MenuDrawNumber(chara.mp, &sprite, pri, 1, 4);
        sprite.p.x = panel->x + 64.0f;
        sprite.p.y = panel->y + 48.0f;
        DrawSprite2D(&sprite, 15, pri, 0x22);
        sprite.p.x += 32.0f;
        MenuDrawNumber(chara.sp, &sprite, pri, 1, 4);
        sprite.p.x = panel->x + 4.0f;
        sprite.p.y = panel->y + 72.0f;
        sprite.tlist = &gMenuTexList;
        sprite.tanim = gMenuElementIconAnim;
        if (chara.status & 0x80) {
            sprite.p.x += 24.0f;
            DrawSprite2D(&sprite, 7, pri, 0x22);
        } else {
            if (chara.status & 0x10) {
                DrawSprite2D(&sprite, 4, pri, 0x22);
            } else
                if (chara.status & 1) {
                DrawSprite2D(&sprite, 0, pri, 0x22);
            }
            sprite.p.x += 24.0f;
            if (chara.status & 0x20) {
                DrawSprite2D(&sprite, 5, pri, 0x22);
            }
            sprite.p.x += 24.0f;
            if (chara.status & 0x40) {
                DrawSprite2D(&sprite, 6, pri, 0x22);
            }
        }
    }
}
