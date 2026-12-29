#include "common.h"
#include "btl_panel.h"

typedef struct {
    s32 index;
    u8 unk4[0x44];
    s32 state;
    u8 unk4C[0xD4];
    s32 *record;
    s32 unk124;
    s32 level;
    s32 experience;
    u8 unk130[0x254 - 0x130];
} Unit;
typedef struct {
    s32 experience;
    u8 unk4[0x14];
} Level;
typedef struct {
    s32 state;
    u8 unk4[8];
    s32 unkC;
    f32 slide[4];
    s32 experience;
    s32 bonus;
    s32 coins;
    s32 gold;
    s32 left[4];
    s32 flash[4];
    Panel boxes[3];
} Screen;
typedef struct {
    s32 experience;
    s32 bonus;
    s32 coins;
    s32 gold;
} Reward;
typedef struct {
    u8 unk0[0x75];
    s8 doubleBonus;
    s8 doubleExperience;
    s8 doubleCoins;
    s8 doubleGold;
} Flags;
extern s32 btlPhase;
extern Flags btlOptions;
extern Reward btlReward;
extern Screen *D_001708FC;
extern Unit btlUnits[];
extern Level *D_00161B08;
extern void PanelSetValue(s32, s32, s32);
extern void *func_0010F410(s32);

void func_00147D30(s32 arg) {
    Screen *screen;
    Unit *unit;
    Panel *box;
    s32 i;
    btlPhase = 2;
    PanelSetValue(4, 0x12, 1);
    if (btlOptions.doubleBonus > 0) {
        btlReward.bonus *= 2;
    }
    if (btlOptions.doubleExperience > 0) {
        btlReward.experience *= 2;
    }
    if (btlOptions.doubleCoins > 0) {
        btlReward.coins *= 2;
    }
    if (btlOptions.doubleGold > 0) {
        btlReward.gold *= 2;
    }
    D_001708FC = func_0010F410(0x178);
    screen = D_001708FC;
    screen->state = 0;
    screen->unkC = arg;
    screen->experience = btlReward.experience;
    screen->slide[0] = 1024.0f;
    screen->bonus = btlReward.bonus;
    screen->slide[1] = 1024.0f;
    screen->coins = btlReward.coins;
    screen->slide[2] = 1024.0f;
    screen->slide[3] = 1024.0f;
    screen->gold = btlReward.gold;
    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        if (unit->state > 0 && unit->level < 99) {
            s32 kind = *btlUnits[i].record - 1;

            screen->left[i] = D_00161B08[kind * 99 + unit->level].experience - unit->experience;
        } else {
            screen->left[i] = 0;
        }
        screen->flash[i] = 0;
    }
    screen->boxes[0].width = 544.0f;
    box = &screen->boxes[0];
    box->height = 104.0f;
    box->x = 48.0f;
    box->y = 1024.0f;
    box->z = -1.58f;
    box->alpha = 1.0f;
    box->kind = 0;
    box->top[0].color = box->top[1].color = 0xE0000020;
    box->bottom[0].color = box->bottom[1].color = 0xA04020A0;
    screen->boxes[1].width = 544.0f;
    box = &screen->boxes[1];
    box->height = 176.0f;
    box->x = 48.0f;
    box->y = 1024.0f;
    box->z = -1.58f;
    box->alpha = 1.0f;
    box->kind = 0;
    box->top[0].color = box->top[1].color = 0xE0000020;
    box->bottom[0].color = box->bottom[1].color = 0xA04020A0;
    screen->boxes[2].width = 544.0f;
    box = &screen->boxes[2];
    box->height = 176.0f;
    box->x = 1024.0f;
    box->y = 192.0f;
    box->z = -1.58f;
    box->alpha = 1.0f;
    box->kind = 0;
    box->top[0].color = box->top[1].color = 0xE0000020;
    box->bottom[0].color = box->bottom[1].color = 0xA04020A0;
}
