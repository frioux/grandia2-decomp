#include "common.h"
#include "battle.h"

extern s32 btlHudDamageNums;
extern s32 btlHudUnitGauges;
extern s32 btlHudEnemyComboPopups;
extern s32 btlHudPartyComboPopups;
extern s32 btlHudStatusIcons;
extern s32 btlHudStatChanges;
extern s32 btlHudLabelMarks;
extern s32 btlHudMissMarkers;

void BtlHudDmgInit(void) {
    s32 *var_v0;
    s32 *var_v0_2;
    s32 *var_v0_3;
    s32 *var_v0_4;
    s32 *var_v0_5;
    s32 *var_v0_6;
    s32 *var_v0_7;
    s32 *var_v0_8;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;
    s32 var_v1_5;
    s32 var_v1_6;
    s32 var_v1_7;
    s32 var_v1_8;
    var_v1 = 0x1F;
    var_v0 = &btlHudDamageNums;
    var_v1_3 = 1;
    do {
        *var_v0 = 0;
        var_v1 -= var_v1_3;
        var_v0 += 12;
    }
    while (var_v1 >= 0);
    var_v0_2 = &btlHudUnitGauges;
    var_v1_2 = 0xB;
    do {
        *var_v0_2 = -var_v1_3;
        var_v1_2 -= 1;
        var_v0_2 += 7;
    }
    while (var_v1_2 >= 0);
    var_v1_3 = 7;
    var_v0_3 = &btlHudEnemyComboPopups;
    do {
        *var_v0_3 = 0;
        var_v1_3 -= 1;
        var_v0_3 += 9;
    }
    while (var_v1_3 >= 0);
    var_v1_4 = 7;
    var_v0_4 = &btlHudPartyComboPopups;
    do {
        *var_v0_4 = 0;
        var_v1_4 -= 1;
        var_v0_4 += 9;
    }
    while (var_v1_4 >= 0);
    var_v1_5 = 0xB;
    var_v0_5 = &btlHudStatusIcons;
    do {
        *var_v0_5 = 0;
        var_v1_5 -= 1;
        var_v0_5 += 1;
    }
    while (var_v1_5 >= 0);
    var_v1_6 = 0xB;
    var_v0_6 = &btlHudStatChanges;
    do {
        *var_v0_6 = 0;
        var_v1_6 -= 1;
        var_v0_6 += 1;
    }
    while (var_v1_6 >= 0);
    var_v1_7 = 0xB;
    var_v0_7 = &btlHudLabelMarks;
    do {
        *var_v0_7 = 0;
        var_v1_7 -= 1;
        var_v0_7 += 1;
    }
    while (var_v1_7 >= 0);
    var_v1_8 = 0xB;
    var_v0_8 = &btlHudMissMarkers;
    do {
        *var_v0_8 = 0;
        var_v1_8 -= 1;
        var_v0_8 += 1;
    }
    while (var_v1_8 >= 0);
}

typedef struct {
    s32 amount;
    u8 pad4[4];
    f32 width;
    u8 padC[4];
    s32 timer;
    u8 pad14[8];
    s32 unit;
    u8 pad20[4];
} Bar136590;

typedef struct {
    s32 order;
    u8 pad4[0x20];
} Order1700A0;


/* Ages eight damage bars and slides each toward the width of its amount. */
void BtlHudComboPopupsUpdate(Bar136590 *bar) {
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++, bar++) {
        f32 target;

        if (bar->amount == 0) {
            continue;
        }
        if (++bar->timer >= 0x81) {
            Order1700A0 *order = (bar->unit >= 4) ? (Order1700A0 *)&btlHudEnemyComboPopups : (Order1700A0 *)&btlHudPartyComboPopups;

            for (j = 0; j < 8; j++, order++) {
                if (bar->amount < order->order) {
                    order->order--;
                }
            }
            bar->amount = 0;
        }
        target = bar->amount * 24.0f + 96.0f;
        if (target < bar->width) {
            bar->width -= 6.0f;
            if (bar->width < target) {
                bar->width = target;
            }
        } else if (bar->width < target) {
            bar->width += 6.0f;
            if (target < bar->width) {
                bar->width = target;
            }
        }
    }
}
