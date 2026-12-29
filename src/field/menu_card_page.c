/* Menu: the memory card page, and drawing whichever page is shown. */
#include "common.h"
#include "field_draw.h"
#include "card.h"
#include "field_card.h"
#include "field_member.h"
#include "field_menu_state.h"
#include "field_save.h"

typedef struct {
    MenuWindow windows[4];
} CardPageWindows;

typedef struct {
    s32 id[8];
} Table;

extern CardPageWindows gMenuCardWindowPlaces;
extern Table gMenuCardUnused;
extern s32 gMenuCardStep;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern volatile s32 gMenuFrame; /* MenuDrawPage matches only with it volatile */
extern u16 gMenuPage;
extern NJS_TEXANIM gMenuColumnCell[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM gMenuArrowAnim[];
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern NJS_TEXLIST gMenuHeadingTexList;
extern s32 PlayTimeSessionSeconds(void);
extern void MenuDrawCellColumn(s32 x, s32 y);
extern void MenuSortByRank(s32 count, s32 *list);
extern void MenuDrawPlayTime(s32 time, f32 x, f32 y);
extern void MenuDrawFaceLevel(NJS_POINT2 pos, s32 unused, s32 icon, s32 value);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawHighlightBar(s32 width, s32 height, f32 x, f32 y);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern void MenuTopDrawPage(void);
extern void MenuItemDrawPage(void);
extern void MenuSkillDrawPage(void);
extern void MenuEquipDrawPage(void);
extern void MenuStatusDrawPage(void);
extern void MenuUpgradeDrawTitle(void);
extern void MenuUpgradeDrawPage(void);
extern void MenuSetSkillDrawPage(void);
extern void MenuTacticsDrawPage(void);
extern void MenuOptionsDrawPage(void);
extern void MenuTopDrawWindows(void);
extern void MenuItemDrawWindows(void);
extern void MenuSkillDrawWindows(void);
extern void MenuEquipDrawWindows(void);
extern void MenuStatusDrawWindows(void);
extern void MenuUpgradeDrawWindows(void);
extern void MenuSetSkillDrawWindows(void);
extern void MenuTacticsDrawWindows(void);
extern void MenuOptionsDrawWindows(void);
extern void MenuCardDrawWindows(void);
extern void MenuMemberPanelsUpdate(void);
extern void MenuDrawDescriptionWindow(void);
extern void MenuDrawDescriptionFrame(void);
extern void MenuDrawTotalsWindow(s32 arg);
extern void MenuMovingWindowDraw(MovingWindow *window, s32 arg);
extern MovingWindow *gMovingWindows;

/* the save list: play time, the party's faces and levels, and the rows with the
 * cursor; the loading pages take the party from the chosen save */
void MenuCardDrawPage(void) {
    NJS_SPRITE sprite;
    CardPageWindows windows = gMenuCardWindowPlaces;
    s32 list[8];
    NJS_POINT2 pos;
    SaveStatus *save = gSaveData;
    SaveMember *m = gMembers;
    s32 member = gMenuState.card.row;
    Table table = gMenuCardUnused;
    s32 time;
    s32 count;
    s32 i;
    s32 j;
    s32 who;
    s32 level;

    sprite.tlist = &gMenuTexList;
    sprite.tanim = gMenuColumnCell;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0.0f;

    if ((gMenuPage == 0xE800) || (gMenuPage == 0xE810)) {
        time = gMenuSaveList[member].playFrames / 30u;
        gMenuMemberCount = 0;
        for (i = 0; i < 8; i++) {
            if (((gMenuSaveList[member].members >> (7 - i)) & 1) && (!((gMenuSaveList[member].away >> (7 - i)) & 1))) {
                gMenuMembers[gMenuMemberCount++] = i;
            }
        }
    } else {
        time = (save->playFrames / 30) + PlayTimeSessionSeconds();
    }
    sprite.tlist = &gMenuHeadingTexList;
    sprite.tanim = gMenuColumnCell;
    sprite.p.x = (windows.windows[0].x + 24.0f) + 12.0f;
    sprite.p.y = windows.windows[0].y + 216.0f;
    DrawSprite2D(&sprite, 7, -16.0f, 0x22);
    if (gMenuMemberCount != 0) {
        MenuDrawPlayTime(time, (windows.windows[0].x + 456.0f) + 12.0f, windows.windows[0].y + 216.0f);
    }
    for (i = 0; i < gMenuMemberCount; i++) {
        if ((gMenuPage == 0xE800) || (gMenuPage == 0xE810)) {
            who = gMenuMembers[i];
            level = gMenuSaveList[member].levels[who];
        } else {
            who = gMenuMembers[i];
            m = &gMembers[who];
            level = m->level;
        }
        pos.x = (windows.windows[0].x + 48.0f) + (i * 132.0f);
        pos.y = windows.windows[0].y + 240.0f;
        MenuDrawFaceLevel(pos, i, who, level);
    }
    sprite.tlist = &gMenuTextTexList;
    sprite.tanim = gMenuColumnCell;
    gMenuColumnCell[8].texid = 0;
    if (gMenuCardStep != 0) {
        if (gMenuCardStep < 3) {
            MenuDrawCellColumn(windows.windows[0].x + 72.0f, (windows.windows[0].y + 48.0f) + 12.0f);
        }
    } else if ((((gMenuSaveList->state == 1) || (gMenuSaveList->state == 2)) || (gMenuSaveList->state == 4)) || (gMenuSaveList->state == 3)) {
        if (gMenuCardStep < 3) {
            MenuDrawCellColumn(windows.windows[0].x + 72.0f, (windows.windows[0].y + 48.0f) + 12.0f);
        }
        MenuDrawCell(gMenuDigitAnim, 32, windows.windows[0].x + 480.0f, (windows.windows[0].y + 312.0f) - 4.0f);
        MenuDrawTextCell(gMenuColumnCell, 12, windows.windows[0].x + 432.0f, (windows.windows[0].y + 312.0f) - 4.0f);
    } else {
        if ((gMenuSaveList->state == 0xFFFFFF01) || (gMenuSaveList->state == 0xFFFFFF03)) {
            MenuDrawCellColumn(windows.windows[0].x + 72.0f, (windows.windows[0].y + 48.0f) + 12.0f);
        } else {
            for (i = 0; i < 6; i++) {
                sprite.tlist = &gMenuTexList;
                sprite.tanim = gMenuDigitAnim;
                sprite.p.x = windows.windows[0].x;
                if (gMenuPage & 1) {
                    sprite.p.y = (windows.windows[0].y + 48.0f) + (i * 72);
                } else {
                    sprite.p.y = (windows.windows[0].y + 48.0f) + (i * 24);
                }
                MenuDrawNumber((gMenuCardTopRow + i) + 1, &sprite, -16.0f, 1, 2);
                MenuDrawCell(gMenuDigitAnim, 19, sprite.p.x, sprite.p.y);
                MenuDrawTextCell(gMenuColumnCell, 8, sprite.p.x + 12.0f, sprite.p.y);
                if (gMenuSaveList[gMenuCardTopRow + i].state == 0) {
                    time = gMenuSaveList[gMenuCardTopRow + i].playFrames / 30u;
                    if (gMenuPage & 1) {
                        sprite.p.y = (windows.windows[0].y + 48.0f) + (i * 72);
                    } else {
                        sprite.p.y = (windows.windows[0].y + 48.0f) + (i * 24);
                    }
                    MenuDrawPlayTime(time, (windows.windows[0].x + 456.0f) + 12.0f, sprite.p.y);
                }
                if (gMenuPage & 1) {
                    count = 0;
                    for (j = 0; j < 8; j++) {
                        if (((gMenuSaveList[gMenuCardTopRow + i].members >> (7 - j)) & 1) && (!((gMenuSaveList[gMenuCardTopRow + i].away >> (7 - j)) & 1))) {
                            list[count++] = j;
                        }
                    }
                    MenuSortByRank(count, list);
                    for (j = 0; j < count; j++) {
                        who = list[j];
                        pos.x = (windows.windows[0].x + 48.0f) + (j * 132.0f);
                        pos.y = sprite.p.y + 24.0f;
                        MenuDrawFaceLevel(pos, j, who, gMenuSaveList[gMenuCardTopRow + i].levels[who]);
                    }
                    if (i > 0) {
                        break;
                    }
                }
                gMenuColumnCell[8].texid++;
            }
            if (gMenuPage & 1) {
                MenuDrawHighlightBar(0x240, 0x48, windows.windows[0].x, (windows.windows[0].y + 48.0f) + ((member - gMenuCardTopRow) * 72));
            } else {
                MenuDrawHighlightBar(0x240, 0x18, windows.windows[0].x, (windows.windows[0].y + 48.0f) + ((member - gMenuCardTopRow) * 24));
            }
        }
        MenuDrawCell(gMenuArrowAnim, 0, (windows.windows[0].x - 24.0f) - __builtin_fabsf((gMenuFrame % 24) - 12.0f), windows.windows[0].y);
        MenuDrawCell(gMenuArrowAnim, 1, ((windows.windows[0].x + windows.windows[0].width) - 12.0f) + __builtin_fabsf((gMenuFrame % 24) - 12.0f), windows.windows[0].y);
    }
}

/* draws one frame of the menu screen numbered in gMenuPage */
void MenuDrawPage(void) {
    gMenuFrame++;
    switch (gMenuPage) {
    case 0xFFFF:
        MenuTopDrawPage();
        break;
    case 0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        MenuItemDrawPage();
        break;
    case 0x1000:
    case 0x1100:
    case 0x1110:
    case 0x1120:
        MenuSkillDrawPage();
        break;
    case 0x2000:
    case 0x2100:
    case 0x2200:
        MenuEquipDrawPage();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        MenuStatusDrawPage();
        break;
    case 0x4000:
        MenuUpgradeDrawTitle();
        /* fall through */
    case 0x4010:
    case 0x4100:
    case 0x4110:
    case 0x4200:
    case 0x4210:
        MenuUpgradeDrawPage();
        break;
    case 0x5000:
    case 0x5100:
    case 0x5200:
        MenuSetSkillDrawPage();
        break;
    case 0x6000:
        MenuTacticsDrawPage();
        break;
    case 0x7000:
        MenuOptionsDrawPage();
        break;
    case 0xE000:
    case 0xE001:
    case 0xE002:
    case 0xE003:
    case 0xE010:
    case 0xE011:
    case 0xE020:
        MenuCardDrawPage();
        break;
    case 0xE800:
    case 0xE810:
        MenuCardDrawPage();
        break;
    }
}

/* runs one frame of the menu screen numbered in gMenuPage: the windows, the screen, then what it shares with others */
void MenuDrawPageWindows(void) {
    MovingWindow *window;
    s32 i;

    if ((gMenuPage & 0xF000) != 0xE000) {
        window = gMovingWindows;
        for (i = 0; i < 8; i++, window++) {
            MenuMovingWindowDraw(window, 0);
        }
    }
    switch (gMenuPage) {
    case 0xFFFF:
        MenuTopDrawWindows();
        break;
    case 0:
    case 0x100:
    case 0x110:
    case 0x120:
    case 0x130:
        MenuItemDrawWindows();
        break;
    case 0x1000:
    case 0x1100:
    case 0x1110:
    case 0x1120:
        MenuSkillDrawWindows();
        break;
    case 0x2000:
    case 0x2100:
    case 0x2200:
        MenuEquipDrawWindows();
        break;
    case 0x3000:
    case 0x3100:
    case 0x3110:
        MenuStatusDrawWindows();
        break;
    case 0x4000:
    case 0x4010:
    case 0x4100:
    case 0x4110:
    case 0x4200:
    case 0x4210:
        MenuUpgradeDrawWindows();
        break;
    case 0x5000:
    case 0x5100:
    case 0x5200:
        MenuSetSkillDrawWindows();
        break;
    case 0x6000:
    case 0x6100:
    case 0x6110:
    case 0x6200:
        MenuTacticsDrawWindows();
        break;
    case 0x7000:
        MenuOptionsDrawWindows();
        break;
    case 0xE000:
    case 0xE001:
    case 0xE002:
    case 0xE003:
    case 0xE010:
    case 0xE011:
    case 0xE020:
        MenuCardDrawWindows();
        break;
    case 0xE800:
    case 0xE810:
        break;
    }
    if (gMenuPage == 0xFFFF || gMenuPage == 0x100 || gMenuPage == 0x110 || gMenuPage == 0x120 || gMenuPage == 0x130 || gMenuPage == 0x1000 || gMenuPage == 0x1110 || gMenuPage == 0x1120 || gMenuPage == 0x2000 || gMenuPage == 0x3000 || gMenuPage == 0x5000) {
        MenuMemberPanelsUpdate();
    }
    if (gMenuPage == 0x130 || gMenuPage == 0x1100 || gMenuPage == 0x4010 || gMenuPage == 0x4110 || gMenuPage == 0x4210) {
        MenuDrawTotalsWindow(1);
    } else if (gMenuPage == 0xFFFF || gMenuPage == 0x1000 || gMenuPage == 0x2000 || gMenuPage == 0x4000 || gMenuPage == 0x4100 || gMenuPage == 0x4200 || gMenuPage == 0x5000) {
        MenuDrawTotalsWindow(0);
    }
    if (!(gMenuPage == 0x3000 || gMenuPage == 0x3100 || gMenuPage == 0 || gMenuPage == 0x1100 || gMenuPage == 0x2100 || gMenuPage == 0x2200 || gMenuPage == 0x4010 || gMenuPage == 0x4110 || gMenuPage == 0x4210 || gMenuPage == 0x5100 || gMenuPage == 0x5200 || gMenuPage == 0xE000 || gMenuPage == 0xE001 || gMenuPage == 0xE002 || gMenuPage == 0xE003 || gMenuPage == 0xE010 || gMenuPage == 0xE011 || gMenuPage == 0xE020 || gMenuPage == 0xE800 || gMenuPage == 0xE810)) {
        MenuDrawDescriptionWindow();
    }
    if (gMenuPage == 0 || gMenuPage == 0x1100 || gMenuPage == 0x4010 || gMenuPage == 0x4110 || gMenuPage == 0x4210 || gMenuPage == 0x5100 || gMenuPage == 0x5200 || gMenuPage == 0x2100 || gMenuPage == 0x2200) {
        MenuDrawDescriptionFrame();
    }
}
