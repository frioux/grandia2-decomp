/* Parked: score 215. Opens a member's command window and marks the enemies that outrank them; a few registers in the outranking loop differ. */
#include "common.h"

typedef struct  {
    u8 unk0[0xA9];
    s8 unkA9;
} Record;
typedef struct  {
    s32 index;
    u8 unk4[0x44];
    s32 state;
    u8 unk4C[0xD4];
    Record *record;
    u8 unk124[4];
    s32 rank;
    u8 unk12C[0x128];
} Actor;
typedef struct  {
    s32 state;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10[8];
    Actor *actor;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    s32 quiet;
    s32 unk3C;
    u8 unk40[0x38];
    s32 unk78;
    u8 unk7C[0x40];
    s32 unkBC;
    u8 unkC0[8];
    s32 counters[12];
} Window;
typedef struct  {
    u8 unk0[0x23];
    u8 options;
} Flags;
extern Actor btlUnits[];
extern Actor D_00162468[];
extern Flags btlOptions;
extern s32 D_001657AC;
extern Window *func_0010F410(s32);
extern void func_00141518(Actor *, s32);
extern void func_00133300(s32);
extern void SePlay(s32, s32);
extern void func_00126508(void);
extern Window *btlTargetMenu;

void func_00139318(Actor *actor) {
    Window *w;
    s32 rank;
    s32 i;
    s32 j;
    Actor *enemy;
    Actor *unit;
    s32 *counter;
    if (btlTargetMenu == 0) {
        w = func_0010F410(0xF8);
        w->state = 0x10;
        w->unk2C = -0.5f;
        w->unk30 = 420.0f;
        w->unk34 = -60.0f;
        w->unkBC = 8;
        btlTargetMenu = w;
        w->unk4 = 0;
        w->unkC = 0;
        w->unk8 = 0;
        w->actor = actor;
        w->unk1C = 0;
        w->unk20 = 0;
        w->unk24 = 0;
        w->unk28 = 0;
        if (D_001657AC != 0) {
            w->quiet = 0;
        } else {
            for (j = 0, enemy = D_00162468; j < 8; j++, enemy++) {
                if ((enemy->state >= 0x40) && (enemy->record->unkA9 > 0)) {
                    break;
                }
            }
            if (j >= 8) {
                btlTargetMenu->quiet = 1;
            } else {
                do {
                }
                while (0);
                btlTargetMenu->quiet = 0;
            }
        }
        unit = btlUnits;
        rank = unit->rank;
        counter = btlTargetMenu->counters;
        for (i = 3; i >= 0; i--) {
            *(counter++) = 0;
            unit += 4;
        }
        unit = btlUnits;
        for (i = 7; i >= 0; i--, unit++, counter++) {
            *counter = 0;
            if (((unit->state >= 0x40) && (rank < unit->rank)) && (((unit->rank - rank) * 0.02f) >= (((s32 (*)(void)) (*((s32 *) 0x101970)))() * 0.000030517578f))) {
                *counter = 1;
            }
        }
        btlTargetMenu->unk78 = 0;
        func_00141518(actor, btlTargetMenu->counters[actor->index]);
        func_00133300(actor->index);
        btlTargetMenu->unk3C = 2;
        SePlay(0x10, 0);
        if (btlOptions.options & 0xF) {
            btlOptions.options &= 0xEF;
        }
        func_00126508();
    }
}
