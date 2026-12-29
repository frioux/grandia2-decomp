#include "common.h"
#include "btl_panel.h"

typedef struct {
    u8 unk0[0x48];
    s32 state;
    u8 unk4C[0x19C];
    s32 command;
    u8 unk1EC[0x68];
} Unit;

typedef struct {
    s32 state;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 step;
    s32 unk20;
    s32 count;
    s32 commands[4];
    s32 choice;
    f32 marks[4];
    Panel panels[2];
} Menu;

typedef struct {
    u8 unk0[0x23];
    u8 options;
} Options;

extern Options btlOptions;
extern Unit btlUnits[];
extern Menu *menuTactics;
extern void *BattleAlloc(s32);

void MenuTacticsOpen(void) {
    Menu *menu;
    Panel *panel;
    s32 count;
    s32 i;

    menuTactics = BattleAlloc(0xA4);
    menu = menuTactics;
    menu->state = 0;
    menu->unk8 = 0xFF;
    menu->unk14 = 1;
    for (count = 0; count < 4; count++) {
        menu->commands[count] = btlUnits[count].command;
    }
    for (count = 0; count < 4 && btlUnits[count].state != 0; count++) {
    }
    menu->count = count;
    menu->choice = btlOptions.options & 0xF;
    menu->marks[0] = menu->marks[1] = menu->marks[2] = menu->marks[3] = 0.0f;
    panel = &menu->panels[0];
    if (menu->choice == 0) {
        for (i = 0; i < menu->count; i++) {
            menu->marks[i] = 1.0f;
        }
        menu->step = 3;
        panel->height = menu->count * 36.0f + 6.0f + 90.0f;
    } else {
        menu->step = 0;
        panel->height = 90.0f;
    }
    panel->width = 240.0f;
    panel->x = 40.0f;
    panel->y = 144.0f;
    panel->z = -2.0f;
    panel->kind = 0;
    panel->alpha = 0.0f;
    panel->top[0].color = panel->top[1].color = 0xE0000020;
    panel->bottom[0].color = panel->bottom[1].color = 0xA04020A0;
    panel = &menu->panels[1];
    panel->width = 272.0f;
    panel->height = 144.0f;
    panel->x = 328.0f;
    panel->y = 160.0f;
    panel->z = -1.8f;
    panel->kind = 5;
    panel->alpha = 0.0f;
    panel->top[0].color = panel->top[1].color = 0xE0000020;
    panel->bottom[0].color = panel->bottom[1].color = 0xA04020A0;
}
