#include "common.h"
#include "field_draw.h"
#include "slots.h"

typedef struct {
    u8 pad0[0x12];
    s8 level;
    u8 pad13[0x21];
    s16 stat[4];
    u8 pad3C[0x30];
} Member;

typedef struct {
    f32 x;
    f32 y;
    s16 unk8;
    s16 side;
} MemberPlace;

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
    u8 pad0[0x28];
    MovingWindow items;
    MovingWindow info;
    u8 pad78[0x28];
    MovingWindow help;
} Screen;

typedef struct {
    MenuWindow window[10];
} Windows;

typedef struct {
    s16 id;
    s16 unk2;
} Item;

extern Windows gMenuEquipWindowPlaces;
extern s32 gMenuState[];
extern s32 gMenuMembers[];
extern s32 gMenuMemberStates[];
extern Member *gMembers;
extern Screen *gMovingWindows;
extern u16 gMenuPage;
extern Item *gMenuEntryLists;
extern NJS_TEXANIM gMenuEquipTextAnim[];
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXLIST gMenuTexList;
extern NJS_TEXLIST gMenuTextTexList;
extern void MenuDrawHelpWindow(void);
extern void MenuDrawWindow(MenuWindow *window, s32 style);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void MenuDrawTextCell(NJS_TEXANIM *tanim, s32 n, f32 x, f32 y);
extern void MenuDrawMemberFace(MemberPlace *place, s32 state, s32 member, s32 level);
extern s32 MemberRecalcStats(Member *member, s16 slot, s32 item, s32 arg3, s32 mode);
extern void MemberEquip(Member *member, s8 slot, s32 item, s32 mode);
extern void MenuDrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 arg2, u8 digits);
extern void MenuDrawNumberEx(NJS_SPRITE *sprite, Number *number);
extern void MenuDrawMemberElements(Member *member, f32 x, f32 y);
extern void MenuMovingWindowDrawDivider(MovingWindow *window, s32 style);

void MenuEquipDrawWindows(void) {
    Windows windows = gMenuEquipWindowPlaces;
    Screen *screen;
    NJS_SPRITE sprite;
    MemberPlace place;
    Member buf[2];
    Number number;
    MovingWindow w;
    s32 who;
    s32 slot;
    s32 row;
    Member *m = gMembers;
    s32 state;
    s32 i;
    s32 diff;
    f32 step;

    who = gMenuState[0x30 / 4];
    slot = gMenuState[0x34 / 4];
    row = gMenuState[0x38 / 4];
    screen = gMovingWindows;
    m += gMenuMembers[who];
    state = gMenuMemberStates[who];
    switch (gMenuPage) {
        case 0x2000:
            MenuDrawHelpWindow();
            MenuDrawWindow(windows.window, 0);
            break;
        case 0x2100:
        case 0x2200:
            sprite.tlist = &gMenuTexList;
            sprite.tanim = gMenuEquipTextAnim;
            sprite.ang = 0;
            sprite.sx = 1.0f;
            sprite.sy = 1.0f;
            sprite.p.z = 0.0f;
            MenuDrawScreenIcon(2, 32.0f, 40.0f);
            MenuDrawTextCell(gMenuEquipTextAnim, 1, 70.0f, 44.0f);
            place.x = screen->items.window.x;
            place.y = screen->items.window.y;
            place.side = 0;
            MenuDrawMemberFace(&place, state, who, m->level);
            memcpy(&buf[0], m, sizeof(Member));
            MemberRecalcStats(&buf[0], 0, 0, 0, 3);
            MemberEquip(&buf[0], -1, 0, 3);
            if (gMenuPage == 0x2200) {
                (*(s32 (**)(void *, void *, s32))memcpySlot)(&buf[1], m, sizeof(Member));
                MemberRecalcStats(&buf[1], 0, 0, 0, 3);
                MemberEquip(&buf[1], slot, gMenuEntryLists[(slot << 8) + row].id, 0);
            }
            gMenuEquipTextAnim[2].texid = 1;
            for (i = 0; i < 4; i++) {
                MenuDrawTextCell(gMenuEquipTextAnim, 2, screen->items.window.x + 120.0f, screen->items.window.y + (i * 0x18));
                sprite.p.x = screen->items.window.x + 120.0f;
                sprite.tlist = &gMenuTexList;
                sprite.tanim = gMenuDigitAnim;
                sprite.p.y = screen->items.window.y + (i * 0x18);
                sprite.p.x += 60.0f;
                gMenuEquipTextAnim[2].texid++;
                switch (i) {
                    case 0:
                        MenuDrawNumber(buf[0].stat[0], &sprite, -16.0f, 1, 3);
                        break;
                    case 1:
                        MenuDrawNumber(buf[0].stat[1], &sprite, -16.0f, 1, 3);
                        break;
                    case 2:
                        MenuDrawNumber(buf[0].stat[2], &sprite, -16.0f, 1, 3);
                        break;
                    case 3:
                        MenuDrawNumber(buf[0].stat[3], &sprite, -16.0f, 1, 3);
                        break;
                }
                if (gMenuPage == 0x2200) {
                    switch (i) {
                        case 0:
                            number.value = buf[1].stat[0];
                            diff = number.value - buf[0].stat[0];
                            break;
                        case 1:
                            number.value = buf[1].stat[1];
                            diff = number.value - buf[0].stat[1];
                            break;
                        case 2:
                            number.value = buf[1].stat[2];
                            diff = number.value - buf[0].stat[2];
                            break;
                        case 3:
                            number.value = buf[1].stat[3];
                            diff = number.value - buf[0].stat[3];
                            break;
                    }
                    number.padding = 1;
                    number.wide = 0;
                    number.pri = -16.0f;
                    number.digits = 3;
                    if (diff != 0) {
                        sprite.tlist = &gMenuTextTexList;
                        sprite.tanim = gMenuEquipTextAnim;
                        DrawSprite2D(&sprite, 7, -16.0f, 0x22);
                        step = 12.0f;
                        number.color = 0;
                        number.suffix = 0;
                        sprite.p.x = (sprite.p.x + step) + step;
                        if (diff > 0) {
                            number.color = 3;
                        } else if (diff <= -1) {
                            number.color = 2;
                        }
                        MenuDrawNumberEx(&sprite, &number);
                    }
                }
            }
            if (gMenuPage == 0x2200) {
                MenuDrawMemberElements(&buf[1], screen->items.window.x, (windows.window[2].y + 120.0f) - 4.0f);
            } else {
                MenuDrawMemberElements(&buf[0], screen->items.window.x, (windows.window[2].y + 120.0f) - 4.0f);
            }
            if (gMenuPage == 0x2100) {
                memcpy(&w, &screen->info, sizeof(MovingWindow));
                w.window.height = 0;
                w.window.y += 40.0f;
                MenuMovingWindowDrawDivider(&w, 0);
            }
            memcpy(&w, &screen->items, sizeof(MovingWindow));
            w.window.height = 0;
            w.window.y += 112.0f;
            MenuMovingWindowDrawDivider(&w, 0);
            memcpy(&w, &screen->help, sizeof(MovingWindow));
            w.window.height = 0;
            w.window.y += 40.0f;
            MenuMovingWindowDrawDivider(&w, 0);
            break;
    }
}
