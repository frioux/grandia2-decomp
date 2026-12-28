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

extern Screen *D_001708FC;
extern Unit D_00161B18[];
extern Level *D_00161B08;
extern void SePlay(s32, f32 *);

void func_00148288(s32 amount) {
    Screen *screen = D_001708FC;
    Unit *unit;
    s32 i;

    for (i = 0, unit = D_00161B18; i < 4; i++, unit++) {
        Level *next;

        if (unit->state > 0 && unit->hp > 0) {
            s32 level = unit->level;

            next = &D_00161B08[level + (*D_00161B18[i].record - 1) * 0x63];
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
