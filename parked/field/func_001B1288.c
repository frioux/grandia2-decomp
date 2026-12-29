/* Score 1685: 2 instructions shorter than the disc. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    MenuWindow windows[7];
} Layout;

typedef struct {
    s32 icon[3];
} Icons;

typedef struct {
    s8 kind;
    s8 level;
    u16 flag;
} Skill;

typedef struct {
    u8 unk0[0x17];
    s8 help;
    u8 unk18[0x54];
} SkillInfo;

typedef struct {
    u8 unk0[0x60];
    s32 page;
    s32 line;
} MenuState;

extern Layout D_002405F8;
extern Icons D_002406C0;
extern MenuState gMenuState;
extern s32 gMenuMembers[];
extern MovingWindow *gMovingWindows;
extern s8 *gMemberSkillTable;
extern SkillInfo *gSkillTable;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMenuUpgradeTextAnim[];
extern u16 gMenuPage;
extern volatile s32 D_00246814;
extern s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
extern void MenuDrawSkillKindIcon(s32 n, f32 x, f32 y);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern void MenuDrawWindowDivider(MenuWindow *window, s32 style);
extern void MenuMovingWindowDrawDivider(MovingWindow *window, s32 style);

void MenuUpgradeDrawWindows(void) {
    Layout layout = D_002405F8;
    NJS_SPRITE sprite;
    MovingWindow moving;
    Icons icons;
    MovingWindow *windows;
    s8 *set;
    SkillInfo *info;
    s32 member;
    s32 line;
    s32 i;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.ang = 0;
    sprite.p.z = 0.0f;
    sprite.tanim = gMenuUpgradeTextAnim;
    set = gMemberSkillTable;
    sprite.tlist = &gMenuTexList;
    line = gMenuState.line;
    windows = gMovingWindows;
    member = gMenuMembers[gMenuState.page];
    info = gSkillTable;
    icons = D_002406C0;
    if ((gMenuPage != 0x4000) || (D_00246814 != gMenuPage)) {
        MenuDrawScreenIcon(4, 32.0f, 40.0f);
        MenuDrawTextCell(gMenuUpgradeTextAnim, 1, 70.0f, 44.0f);
        sprite.tlist = &gMenuTexList;
    }
    do {
    }
    while (0);
    D_00246814 = gMenuPage;
    if ((gMenuPage & 0xF0) == 0) {
        sprite.tanim = gMenuUpgradeTextAnim;
        sprite.p.x = 70.0f;
        sprite.p.y = 48.0f;
        for (i = 0; i < 3; i++) {
            sprite.p.x = (i * 48) + 328.0f;
            DrawSprite2D(&sprite, icons.icon[i] + 2, -16.0f, 0x22);
        }
    }
    switch (gMenuPage) {
        case 0x4010: {
            Skill *skill;
            set += (member * 24) + 0x18;
            skill = ((Skill *) set) + line;
            info += skill->kind;
            if (ScriptVarCompare(1, 8, skill->flag, 3) != 0) {
                MenuDrawSkillKindIcon(info->help, 40.0f, 408.0f);
            }
            ((s32 (*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))(&moving, &windows[1], sizeof(MovingWindow));
            do {
            }
            while (0);
            moving.window.y += 40.0f;
            moving.window.height = 0;
            MenuMovingWindowDrawDivider(&moving, 0);
            break;
        }
        case 0x4110:
            ((s32 (*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))(&moving, &windows[1], sizeof(MovingWindow));
            moving.window.y += 40.0f;
            moving.window.height = 0;
            MenuMovingWindowDrawDivider(&moving, 0);
            ((s32 (*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))(&moving, &windows[2], sizeof(MovingWindow));
            moving.window.y += 64.0f;
            moving.window.height = 0;
            MenuMovingWindowDrawDivider(&moving, 0);
            break;
        case 0x4000:
        case 0x4100:
        case 0x4200:
            MenuDrawWindow(&layout.windows[0], 0);
            MenuDrawWindowDivider(&layout.windows[3], 0);
            break;
        case 0x4210:
            ((s32 (*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))(&moving, &windows[1], sizeof(MovingWindow));
            moving.window.y += 40.0f;
            moving.window.height = 0;
            MenuMovingWindowDrawDivider(&moving, 0);
            ((s32 (*)(void *, void *, s32)) (*((s32 *) 0x1019A0)))(&moving, &windows[2], sizeof(MovingWindow));
            moving.window.y += 64.0f;
            moving.window.height = 0;
            MenuMovingWindowDrawDivider(&moving, 0);
            break;
    }
}
