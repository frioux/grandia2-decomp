/* Parked: score 480. 4 bytes short; the skill table is indexed differently in the loop. */
#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))

typedef struct {
    u8 unk0[0x10];
    s16 unk10;
    u8 unk12[0x26 - 0x12];
    s16 unk26;
    s16 unk28;
    u8 unk2A[0x32 - 0x2A];
    u8 unk32;
    u8 unk33;
    s16 unk34;
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    u8 unk3C[0x50 - 0x3C];
} Kind;

typedef struct {
    u8 unk0[0x12];
    s8 unk12;
    u8 unk13;
    s32 unk14;
    u8 unk18[6];
    s16 unk1E;
    u8 unk20[2];
    s16 unk22;
    u8 unk24[2];
    s16 unk26;
    u8 unk28[0x40 - 0x28];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 unk4C;
    s8 skills[6];
    s8 levels[6];
    u8 unk59[0x67 - 0x59];
    u8 unk67;
    s8 unk68;
} Data;

typedef struct {
    s32 id;
    u8 unk4[0xC];
    Data *data;
} Source;

typedef struct {
    Data *data;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 unk24[0x3C - 0x24];
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 first[6];
    s32 second[6];
    u8 unk84[0x9C - 0x84];
    s32 unk9C;
    u8 unkA0[0xC4 - 0xA0];
    s32 unkC4;
    s32 unkC8;
    s32 unkCC;
    s32 unkD0;
    u8 unkD4[0xDC - 0xD4];
    s32 unkDC;
    s32 unkE0;
    s32 unkE4;
    s32 unkE8;
    s32 unkEC;
    s32 unkF0;
    s32 unkF4;
    s32 unkF8;
    s32 unkFC;
    s32 unk100;
    s32 unk104;
    s32 unk108;
    s32 unk10C;
    s32 unk110;
    s32 unk114;
    s32 unk118;
    s32 unk11C;
    u8 unk120[8];
    f32 unk128;
} Stats;

typedef struct {
    u8 unk0[0x124];
    Stats stats;
} Unit;

typedef struct {
    s8 first;
    s8 second;
    s8 unk2[2];
} Step;

typedef struct {
    Step steps[6];
} Skill;

extern Kind *D_00161B00;
extern Skill *D_00161B0C;
extern s32 btlStartMode;
extern s32 gSpecialBattle;
extern void func_0014A520(Unit *, Stats *, Data *);

void func_0014B630(Unit *unit, Source *source, s32 unused) {
    Stats *stats = &unit->stats;
    Data *data = source->data;
    Kind *kind = &D_00161B00[source->id - 1];
    s32 i;

    stats->unkCC = kind->unk26;
    stats->unkD0 = kind->unk28;
    stats->unkDC = kind->unk10;
    stats->unkE0 = kind->unk32;
    stats->unk110 = kind->unk34;
    stats->unk114 = kind->unk36;
    stats->unk118 = kind->unk38;
    stats->unk11C = kind->unk3A;
    stats->data = data;
    if (btlStartMode != 0 && (u32)(gSpecialBattle - 0x65) >= 5) {
        stats->unk3C = data->unk40;
        stats->unk40 = data->unk42;
        stats->unk44 = data->unk44;
        stats->unk48 = data->unk46;
        stats->unk4C = data->unk48;
        stats->unk50 = data->unk4A;
        for (i = 0; i < 6; i++) {
            s32 skill = *(s8 *)((u8 *)data + 0x4D + i);

            if (skill != 0) {
                Step *step = &D_00161B0C[skill - 50].steps[data->levels[i]];

                stats->first[i] = step->first;
                stats->second[i] = step->second;
            }
        }
    }
    func_0014A520(unit, stats, data);
    stats->unk4 = data->unk12;
    stats->unk8 = data->unk14;
    stats->unk10 = data->unk1E;
    stats->unk18 = data->unk22;
    stats->unk20 = data->unk26;
    stats->unk9C = data->unk67;
    stats->unkC4 = data->unk68;
    stats->unkE4 = 0;
    stats->unkE8 = 0;
    stats->unkEC = 0;
    stats->unkF0 = 0;
    stats->unkF4 = 0;
    stats->unkF8 = 0;
    stats->unkFC = SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f * 100.0f;
    stats->unk100 = 0;
    stats->unk104 = 0;
    stats->unk108 = SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f * 100.0f;
    stats->unk10C = SLOT(s32 (*)(void), 0x101970)() * 0.000030517578f * 100.0f;
    stats->unk128 = 0.01f;
}
