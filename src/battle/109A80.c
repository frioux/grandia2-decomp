#include "common.h"
#include "slots.h"

typedef struct {
    s32 money; /* +0x0 */
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10[4];
    u8 pad20[3];
    u8 unk23;
    u8 items[0x100]; /* +0x24 */
    u8 pad124[0x306];
    u8 place; /* +0x42A */
    u8 pad42B[0x112];
    u8 unk53D;
    u8 config; /* +0x53E */
    u8 pad53F[0x11D];
    f32 gauge; /* +0x65C */
    s32 pad660[6];
} Save;

typedef struct {
    s32 id;
    u8 pad4[8];
} HandoffMember;

typedef struct {
    s32 id;
    s32 count;
    u8 pad8[0x18];
} HandoffEnemy;

typedef struct {
    s32 memberCount;
    HandoffMember members[4];
    s32 enemyCount; /* +0x34 */
    HandoffEnemy enemies[13];
    s32 unk1D8;
    s32 formation; /* +0x1DC */
    u8 pad1E0[0x28];
    Save *save; /* +0x208 */
} Handoff;

typedef struct {
    s32 formation;
    s32 place;
    s32 pace;
    s32 unkC;
    u8 members[4]; /* +0x10 */
    u8 enemies[8]; /* +0x14 */
} StageSetup;

typedef struct {
    u8 pad0[8];
    s32 unk8;
    u8 padC[0x30];
    s32 unk3C;
    s32 unk40;
    s32 unk44;
    s32 unk48;
    s32 unk4C;
    s32 unk50;
    s32 unk54[6];
    s32 unk6C[6];
    u8 pad84[0x1D0];
} Sheet;

extern volatile u32 btlFlags;
extern s32 btlStartMode;
extern Handoff *btlHandoff;
extern Save btlOptions;
extern StageSetup btlStageSetup;
extern s32 btlEnemyAltSet;
extern s32 btlEnemyRemapped;
extern s32 btlFormationOverride;
extern Sheet btlUnitSheets[];
extern s32 btlCommonBank;
extern char btlCommonBankFile[];
extern u8 *btlEggSpells;
extern u8 *btlChrSkills;
extern s32 BtlFileLoad(char *name, void *buffer);
extern s32 UtilReadInt(char **cursor, s32 skip);
extern void UtilReadWord(char **cursor, char *out);

#define READ_LEVELS(out)                                                                                               \
    {                                                                                                                  \
        s32 j;                                                                                                         \
        for (j = 0; j < 6; j++) {                                                                                      \
            out[0] = UtilReadInt(&cursor, 0);                                                                          \
            out[1] = UtilReadInt(&cursor, 0);                                                                          \
            out += 4;                                                                                                  \
        }                                                                                                              \
    }                                                                                                                  \
    UtilReadInt(&cursor, 1);

/* Fills the options, the stage, the party and the enemies of a battle: from
 * what the field hands over, or for the debug start from a text file. */
void BtlSetupLoad(void) {
    btlEnemyRemapped = 0;
    btlEnemyAltSet = 0;
    btlFormationOverride = 0;
    if (btlStartMode != 0) {
        s32 i;
        s32 j;
        s32 n;

        btlOptions = *btlHandoff->save;
        for (i = 0; i < 4; i++) {
            btlStageSetup.members[i] = 0;
        }
        for (i = 0; i < 8; i++) {
            btlStageSetup.enemies[i] = 0;
        }
        for (i = 0; i < btlHandoff->memberCount; i++) {
            btlStageSetup.members[i] = btlHandoff->members[i].id;
        }
        n = 0;
        for (i = 0; i < btlHandoff->enemyCount; i++) {
            for (j = 0; j < btlHandoff->enemies[i].count; j++) {
                if (btlHandoff->enemies[i].id > 200) {
                    btlHandoff->enemies[i].id -= 100;
                    btlEnemyAltSet = 1;
                }
                switch (btlHandoff->enemies[i].id) {
                case 106:
                    btlHandoff->enemies[i].id = 17;
                    btlEnemyRemapped = 1;
                    btlFormationOverride = 47;
                    break;
                case 107:
                    btlHandoff->enemies[i].id = 58;
                    btlEnemyRemapped = 1;
                    break;
                case 108:
                    btlHandoff->enemies[i].id = 26;
                    btlEnemyRemapped = 1;
                    break;
                }
                btlStageSetup.enemies[n++] = btlHandoff->enemies[i].id;
            }
        }
        btlFlags = 0x240000;
        btlStageSetup.formation = btlHandoff->formation;
        btlStageSetup.place = btlOptions.place;
        btlStageSetup.pace = (btlOptions.config & 0x30) >> 4;
    } else {
        char *cursor;
        char *file;
        s32 i;
        u8 *level;
        s32 item;

        file = (*((char *(**)(s32))memAllocSlot))(0x2000);
        if (!BtlFileLoad(STR_00166218, file)) {
            memFree(file);
            return;
        }
        cursor = file;
        UtilReadInt(&cursor, 1);
        UtilReadInt(&cursor, 1);
        btlCommonBank = UtilReadInt(&cursor, 0);
        UtilReadWord(&cursor, btlCommonBankFile);
        btlStageSetup.formation = UtilReadInt(&cursor, 1);
        btlStageSetup.place = UtilReadInt(&cursor, 1);
        btlStageSetup.pace = UtilReadInt(&cursor, 1);
        btlFlags = 0x40000;
        if (UtilReadInt(&cursor, 1)) {
            btlFlags |= 0x200000;
        }
        if (UtilReadInt(&cursor, 1)) {
            btlFlags |= 0x400000;
        }
        if (UtilReadInt(&cursor, 1)) {
            btlFlags |= 0x800000;
        }
        if (!UtilReadInt(&cursor, 1)) {
            btlFlags |= 0x100000;
        }
        UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[0] = UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[1] = UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[2] = UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[3] = UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[4] = UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[5] = UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[6] = UtilReadInt(&cursor, 1);
        btlStageSetup.enemies[7] = UtilReadInt(&cursor, 1);
        UtilReadInt(&cursor, 1);
        btlStageSetup.members[0] = UtilReadInt(&cursor, 1);
        btlStageSetup.members[1] = UtilReadInt(&cursor, 1);
        btlStageSetup.members[2] = UtilReadInt(&cursor, 1);
        btlStageSetup.members[3] = UtilReadInt(&cursor, 1);
        UtilReadInt(&cursor, 1);
        {
            s32 i;
            for (i = 0; i < 4; i++) {
                Sheet *sheet = &btlUnitSheets[i];
                s32 j;

                UtilReadInt(&cursor, 1);
                sheet->unk8 = UtilReadInt(&cursor, 1);
                sheet->unk3C = UtilReadInt(&cursor, 1);
                sheet->unk40 = UtilReadInt(&cursor, 1);
                sheet->unk44 = UtilReadInt(&cursor, 1);
                sheet->unk48 = UtilReadInt(&cursor, 1);
                sheet->unk4C = UtilReadInt(&cursor, 1);
                sheet->unk50 = UtilReadInt(&cursor, 1);
                for (j = 0; j < 6; j++) {
                    sheet->unk54[j] = UtilReadInt(&cursor, 0);
                    sheet->unk6C[j] = UtilReadInt(&cursor, 0);
                }
                UtilReadInt(&cursor, 1);
            }
        }
        UtilReadInt(&cursor, 1);
        {
            s32 i;
            u8 *level = btlChrSkills + 0x18;

            for (i = 0; i < 13; i++) {
                READ_LEVELS(level)
            }
        }
        UtilReadInt(&cursor, 1);
        {
            s32 i;
            u8 *level;
            level = btlEggSpells + 0x48;
            for (i = 1; i < 5; i++) {
                UtilReadInt(&cursor, 1);
                READ_LEVELS(level)
                READ_LEVELS(level)
                READ_LEVELS(level)
            }
            for (; i < 11; i++) {
                s32 j;

                for (j = 0; j < 18; j++) {
                    level[1] = 0;
                    level[0] = 0;
                    level += 4;
                }
            }
        }
        UtilReadInt(&cursor, 1);
        if (UtilReadInt(&cursor, 1)) {
            do {
                item = UtilReadInt(&cursor, 0);
                btlOptions.items[item] = UtilReadInt(&cursor, 1);
            } while (item != 0);
        } else {
            btlOptions.items[0] = 1;
        }
        memFree(file);
        btlOptions.unk4 = 1234567;
        btlOptions.unk8 = 12345;
        btlOptions.unkC = 12345;
        btlOptions.money = 0;
        btlOptions.unk23 = 0;
        btlOptions.unk10[0] = 0;
        btlOptions.unk10[1] = 0;
        btlOptions.unk10[2] = 0;
        btlOptions.unk10[3] = 0;
        btlOptions.gauge = 0.0f;
        btlOptions.unk53D = 0xC0;
    }
    btlStageSetup.unkC = 0;
}
