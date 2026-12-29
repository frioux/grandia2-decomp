#include "common.h"
#include "field_draw.h"
#include "slots.h"

/* called as if it returned an s32, which is what the disc's code has */
#define sysMemcpy ((s32 (*)(void *, void *, s32))*(s32 *)memcpySlot)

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

/* a member's six skills, indexed by member + 1 */
typedef struct {
    Skill slot[6];
} SkillRow;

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

extern Layout gMenuUpgradeWindowPlaces;
extern Icons gMenuUpgradeIcons;
extern MenuState gMenuState;
extern s32 gMenuMembers[];
extern MovingWindow *gMovingWindows;
extern SkillRow *gMemberSkillTable;
extern SkillInfo *gSkillTable;
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXANIM gMenuUpgradeTextAnim[];
extern u16 gMenuPage;
extern s32 gMenuUpgradeLastPage;
extern s32 ScriptVarCompare(u8 width, u16 offset, u32 value, u8 op);
extern void MenuDrawSkillKindIcon(s32 n, f32 x, f32 y);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern void MenuDrawWindowDivider(MenuWindow *window, s32 style);
extern void MenuMovingWindowDrawDivider(MovingWindow *window, s32 style);

void MenuUpgradeDrawWindows(void) {
    Layout layout = gMenuUpgradeWindowPlaces;
    NJS_SPRITE sprite;
    MovingWindow moving;
    MovingWindow *windows = gMovingWindows;
    SkillRow *set = gMemberSkillTable;
    SkillInfo *info = gSkillTable;
    s32 line = gMenuState.line;
    Icons icons = gMenuUpgradeIcons;
    s32 member;
    s32 i;

    member = gMenuMembers[gMenuState.page];
    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuUpgradeTextAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;
    if ((gMenuPage != 0x4000) || (gMenuUpgradeLastPage != 0x4000)) {
        MenuDrawScreenIcon(4, 32.0f, 40.0f);
        MenuDrawTextCell(gMenuUpgradeTextAnim, 1, 70.0f, 44.0f);
    }
    gMenuUpgradeLastPage = gMenuPage;
    sprite.tlist = &gMenuTexList;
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
            set += member + 1;
            info += set->slot[line].kind;
            if (ScriptVarCompare(1, 8, set->slot[line].flag, 3) != 0) {
                MenuDrawSkillKindIcon(info->help, 40.0f, 408.0f);
            }
            sysMemcpy(&moving, &windows[1], sizeof(MovingWindow));
            moving.window.y += 40.0f;
            moving.window.height = 0;
            MenuMovingWindowDrawDivider(&moving, 0);
            break;
        }
        case 0x4110:
            sysMemcpy(&moving, &windows[1], sizeof(MovingWindow));
            moving.window.y += 40.0f;
            moving.window.height = 0;
            MenuMovingWindowDrawDivider(&moving, 0);
            sysMemcpy(&moving, &windows[2], sizeof(MovingWindow));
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
            sysMemcpy(&moving, &windows[1], sizeof(MovingWindow));
            moving.window.y += 40.0f;
            moving.window.height = 0;
            MenuMovingWindowDrawDivider(&moving, 0);
            sysMemcpy(&moving, &windows[2], sizeof(MovingWindow));
            moving.window.y += 64.0f;
            moving.window.height = 0;
            MenuMovingWindowDrawDivider(&moving, 0);
            break;
    }
}
