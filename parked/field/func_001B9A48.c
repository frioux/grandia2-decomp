/* Score about 670: same code apart from the order of the prologue and set-up. Needs its jump table (0x240E20). */
#include "common.h"
#include "field_draw.h"

typedef struct {
    u8 unk0[0x28];
    s16 stats[6];
    u8 unk34[0x38];
} Member;

#define sysMemcpy (((void *(**)(void *, void *, s32))0x1019A0)[0])

extern NJS_TEXANIM D_00240E00;
extern Member *D_0023A360;
extern NJS_TEXLIST D_002397D0;
extern NJS_TEXLIST D_002397D8;
extern NJS_TEXANIM D_002410E0[];
extern void func_001C9288(Member *member, s32 a, s32 b, s32 c, s32 d);
extern void func_001BE7E0(s32 value, NJS_SPRITE *sprite, s32 arg2, u8 digits, f32 pri);

/* a member's six attributes, in two columns of three labelled rows */
void func_001B9A48(s32 index, s32 label, f32 x, f32 y) {
    Member member;
    NJS_SPRITE sprite;
    NJS_TEXANIM anim = D_00240E00;
    s32 column;
    s32 row;

    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    sysMemcpy(&member, &D_0023A360[index], sizeof(Member));
    func_001C9288(&member, 0, 0, 0, 3);
    anim.texid = label;
    for (column = 0; column < 2; column++) {
        for (row = 0; row < 3; row++) {
            sprite.tlist = &D_002397D8;
            sprite.p.x = x + 16.0f + column * 112;
            sprite.tanim = &anim;
            sprite.p.y = y + row * 24;
            DrawSprite2D(&sprite, 0, -16.0f, 0x22);
            sprite.p.x += 56.0f;
            anim.texid++;
            sprite.tlist = &D_002397D0;
            sprite.tanim = D_002410E0;
            switch (row + column * 3) {
            case 0:
                func_001BE7E0(member.stats[0], &sprite, 1, 3, -16.0f);
                break;
            case 1:
                func_001BE7E0(member.stats[2], &sprite, 1, 3, -16.0f);
                break;
            case 2:
                func_001BE7E0(member.stats[4], &sprite, 1, 3, -16.0f);
                break;
            case 3:
                func_001BE7E0(member.stats[1], &sprite, 1, 3, -16.0f);
                break;
            case 4:
                func_001BE7E0(member.stats[3], &sprite, 1, 3, -16.0f);
                break;
            case 5:
                func_001BE7E0(member.stats[5], &sprite, 1, 3, -16.0f);
                break;
            }
        }
    }
}
