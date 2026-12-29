#include "common.h"

typedef struct  {
    u8 pad0[0x4C];
    s8 count;
    s8 ids[6];
    s8 levels[6];
} Who1C8E60;
typedef struct  {
    u8 pad0[0x44];
    s32 data;
    u8 pad48[8];
} Item1C8E60;
typedef struct  {
    u8 pad0[0x1A];
    u8 kind;
} Data1C8E60;
typedef struct  {
    u8 pad0[0x2B];
    s8 grow[8];
    u8 pad33[0xB];
    s16 step;
    u8 pad40[0x28];
} Skill1C8E60;
typedef struct  {
    s8 entry[6][4];
} Row1C8E60;
typedef struct  {
    s32 v[8];
} Stats1C8E60;
extern Item1C8E60 *gItemTable;
extern Row1C8E60 *gSetSkillBookTable;
extern Skill1C8E60 *gSetSkillTable;

/* adds what the skills of the worn set books give to the elements, kept to 0..9 */
void MemberAddSetSkillBonus(Who1C8E60 *who, Stats1C8E60 *stats) {
    Item1C8E60 *item = gItemTable;
    Row1C8E60 *row = gSetSkillBookTable;
    Skill1C8E60 *skill = gSetSkillTable;
    Data1C8E60 *data;
    s32 id;
    s32 i;
    s32 j;
    f32 rate;

    for (i = 0; i < who->count; i++) {
        id = who->ids[i];
        if (id == 0) {
            continue;
        }
        item = gItemTable;
        item += id;
        data = (Data1C8E60 *) ((u8 *) gItemTable + item->data);
        row = gSetSkillBookTable;
        row += data->kind;
        skill = gSetSkillTable;
        skill += row->entry[who->levels[i]][0];
        rate = 100.0f;
        for (j = 0; j < row->entry[who->levels[i]][1] - 1; j++) {
            rate += skill->step;
        }
        rate /= 100.0f;
        stats->v[0] += skill->grow[0] * rate;
        if (stats->v[0] < 0) {
            stats->v[0] = 0;
        }
        if (stats->v[0] >= 10) {
            stats->v[0] = 9;
        }
        stats->v[1] += skill->grow[1] * rate;
        if (stats->v[1] < 0) {
            stats->v[1] = 0;
        }
        if (stats->v[1] >= 10) {
            stats->v[1] = 9;
        }
        stats->v[2] += skill->grow[2] * rate;
        if (stats->v[2] < 0) {
            stats->v[2] = 0;
        }
        if (stats->v[2] >= 10) {
            stats->v[2] = 9;
        }
        stats->v[3] += skill->grow[3] * rate;
        if (stats->v[3] < 0) {
            stats->v[3] = 0;
        }
        if (stats->v[3] >= 10) {
            stats->v[3] = 9;
        }
        stats->v[4] += skill->grow[4] * rate;
        if (stats->v[4] < 0) {
            stats->v[4] = 0;
        }
        if (stats->v[4] >= 10) {
            stats->v[4] = 9;
        }
        stats->v[5] += skill->grow[5] * rate;
        if (stats->v[5] < 0) {
            stats->v[5] = 0;
        }
        if (stats->v[5] >= 10) {
            stats->v[5] = 9;
        }
        stats->v[6] += skill->grow[6] * rate;
        if (stats->v[6] < 0) {
            stats->v[6] = 0;
        }
        if (stats->v[6] >= 10) {
            stats->v[6] = 9;
        }
        stats->v[7] += skill->grow[7] * rate;
        if (stats->v[7] < 0) {
            stats->v[7] = 0;
        }
        if (stats->v[7] >= 10) {
            stats->v[7] = 9;
        }
    }
}
