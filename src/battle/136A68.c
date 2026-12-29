#include "common.h"

typedef struct {
    s32 value;
    f32 slide;
    f32 y;
    f32 width;
    s32 timer;
    s32 count;
    s32 bonus;
    s32 kind;
    s32 name;
} Popup;
typedef struct {
    s32 count;
    s32 total;
    s32 unk8;
    f32 unkC;
    f32 unk10;
    s32 unk14;
    s32 timer;
} Hits;
typedef struct {
    s32 record;
    u8 unk4[0x74];
    s8 kind;
} ActorData;
typedef struct {
    u8 unk0[0x120];
    ActorData *data;
    u8 unk124[0x130];
} Actor;
extern Hits btlHudUnitGauges[];
extern Popup btlHudEnemyComboPopups[];
extern Popup btlHudPartyComboPopups[];
extern Actor btlUnits[];
extern s32 gSpecialBattle;
extern s32 UtilSplitDigits(s32, s32 *);
extern f32 *UnitPartPosition(s32, s32);
extern void UtilWorldToScreen(s32, f32 *, f32 *);

void BtlHudComboPopupAdd(s32 index) {
    Hits *hits = &btlHudUnitGauges[index];
    f32 screen[2];
    s32 digits[8];
    Popup *slot;
    Popup *p;
    s32 i;
    s32 last;
    f32 width;

    if (hits->count >= 2 || (index >= 4 && hits->count > 0 && gSpecialBattle > 0 && gSpecialBattle < 10)) {
        slot = index >= 4 ? btlHudEnemyComboPopups : btlHudPartyComboPopups;
        for (i = 0; i < 8; i++, slot++) {
            if (slot->value == 0) {
                break;
            }
        }
        if (i >= 8) {
            if (hits->timer <= 0) {
                hits->count = -1;
            } else {
                hits->count = 0;
            }
            return;
        }
        last = 0;
        p = index >= 4 ? btlHudEnemyComboPopups : btlHudPartyComboPopups;
        for (i = 0; i < 8; i++, p++) {
            if (last < p->value) {
                last = p->value;
            }
        }
        slot->value = last + 1;
        slot->timer = 0;
        slot->count = hits->count;
        slot->bonus = hits->total;
        slot->kind = index;
        slot->name = index < 4 ? btlUnits[index].data->record - 1 : btlUnits[index].data->kind;
        UtilWorldToScreen(0, UnitPartPosition(index, 1), screen);
        screen[0] -= 41.0f;
        screen[1] += 48.0f;
        slot->y = 0.0f;
        if (screen[0] < -256.0f || screen[0] > 896.0 || screen[1] < -64.0f || screen[1] > 544.0) {
            slot->slide = index >= 4 ? -256.0f : 256.0f;
            slot->y = slot->value * 24.0f + 96.0f;
        }
        width = (8 - UtilSplitDigits(hits->count, digits)) * 16.0f;
        if (index >= 4) {
            if (slot->y == 0.0f) {
                slot->slide = screen[0] - width * 0.5f - 20.0f;
            }
            slot->width = 24.0f;
        } else {
            if (slot->y == 0.0f) {
                slot->slide = screen[0] - width * 0.5f - 620.0f;
            }
            width += (8 - UtilSplitDigits(hits->total, digits)) * 15.0f;
            slot->width = -(width + 24.0f + 8.0f + 32.0f + 4.0f + 48.0f);
        }
        if (slot->y == 0.0f) {
            slot->slide -= slot->width;
            slot->y = screen[1] - 12.0f;
        }
    }
    if (hits->timer <= 0) {
        hits->count = -1;
    } else {
        hits->count = 0;
    }
}
