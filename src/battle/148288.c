#include "common.h"

typedef struct {
    s32 index;
    u8 unk4[0x44];
    s32 state;
    u8 unk4C[0xD4];
    s32 *record;
    s32 unk124;
    s32 level;
    s32 experience;
    u8 unk130[4];
    s32 hp;
    u8 unk138[0x254 - 0x138];
} Unit;

typedef struct {
    u8 unk0[0x20];
    s32 kind;
    u8 unk24[0x140 - 0x24];
} Record;

typedef struct {
    s32 experience;
    u8 unk4[0x14];
} Level;

typedef struct {
    u8 unk0[0x30];
    s32 left[4];
    s32 flash[4];
} Screen;

extern Screen *btlResult;
extern Unit btlUnits[];
extern Level *gLevelTables;
extern void SePlay(s32, f32 *);

void BtlResultExpStep(s32 amount) {
    Screen *screen = btlResult;
    Unit *unit;
    s32 i;

    for (i = 0, unit = btlUnits; i < 4; i++, unit++) {
        Level *next;

        if (unit->state > 0 && unit->hp > 0) {
            s32 level = unit->level;

            next = &gLevelTables[level + (*btlUnits[i].record - 1) * 0x63];
            unit->experience += amount;
            if (unit->experience < 0) {
                unit->experience = 0;
            } else if (unit->experience > 9999999) {
                unit->experience = 9999999;
            }
            if (level < 0x63) {
                screen->left[i] -= amount;
                while (unit->level < 0x63 && unit->experience >= next->experience) {
                    next++;
                    unit->level++;
                }
                if (screen->left[i] <= 0) {
                    SePlay(0xD, 0);
                    screen->flash[i] = 0x40;
                    if (unit->level < 0x63) {
                        screen->left[i] = next->experience - unit->experience;
                    } else {
                        screen->left[i] = 0;
                    }
                }
            }
        }
    }
}
