/* Parked: score 5855. Loads a battle's setup; the loops keep other registers. */
#include "common.h"
#include "slots.h"

typedef struct  {
    s32 words[0x19E];
} Save00109A80;
typedef struct  {
    s32 id;
    u8 pad4[8];
} Ally00109A80;
typedef struct  {
    s32 id;
    s32 count;
    u8 pad8[0x18];
} Group00109A80;
typedef struct  {
    s32 allyCount;
    Ally00109A80 allies[4];
    s32 groupCount;
    Group00109A80 groups[13];
    s32 enemies;
    s32 count;
    u8 pad1E0[0x28];
    Save00109A80 *save;
} Request00109A80;
typedef struct  {
    s32 count;
    s32 kind;
    s32 pace;
    s32 unkC;
    u8 unk10[4];
    u8 unk14[8];
} Setup00109A80;
typedef struct  {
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
} Stats00109A80;
extern volatile u32 btlFlags;
extern s32 btlStartMode;
extern Request00109A80 *btlHandoff;
extern u8 btlOptions[];
extern u8 btlItemCounts[];
extern Setup00109A80 btlStageSetup;
extern u8 D_001655D8[];
extern u8 D_001655DC[];
extern s32 D_001656E0;
extern s32 D_001657AC;
extern s32 D_001657B0;
extern Stats00109A80 D_00161C3C[];
extern char D_00166218[];
extern s32 D_00161AD8;
extern char D_00161AE0[];
extern u8 *btlEggSpells;
extern u8 *btlChrSkills;
extern s32 BtlFileLoad(char *name, void *buffer);
extern s32 UtilReadInt();
extern void UtilReadWord(char **cursor, char *out);

void func_00109A80(void) {
    char *cursor;
    char *file;
    Stats00109A80 *stats;
    u8 *out;
    s32 id;
    s32 key;
    s32 i;
    s32 i_b;
    s32 j;
    s32 j_b;
    s32 k;
    s32 n;
    D_001657AC = 0;
    D_001656E0 = 0;
    D_001657B0 = 0;
    if (btlStartMode != 0) {
        *((Save00109A80 *) btlOptions) = *btlHandoff->save;
        for (i_b = 0; i_b < 4; i_b++) {
            btlStageSetup.unk10[i_b] = 0;
        }
        for (i = 0; i < 8; i++) {
            btlStageSetup.unk14[i] = 0;
        }
        for (i = 0; i < btlHandoff->allyCount; i++) {
            D_001655D8[i] = btlHandoff->allies[i].id;
        }
        n = 0;
        for (i = 0; i < btlHandoff->groupCount; i++) {
            for (j_b = 0; j_b < btlHandoff->groups[i].count; j_b++) {
                if (btlHandoff->groups[i].id >= 0xC9) {
                    btlHandoff->groups[i].id -= 100;
                    D_001656E0 = 1;
                }
                switch (btlHandoff->groups[i].id) {
                    case 0x6A:
                        btlHandoff->groups[i].id = 0x11;
                        D_001657AC = 1;
                        D_001657B0 = 0x2F;
                        break;
                    case 0x6B:
                        btlHandoff->groups[i].id = 0x3A;
                        D_001657AC = 1;
                        break;
                    case 0x6C:
                        btlHandoff->groups[i].id = 0x1A;
                        D_001657AC = 1;
                        break;
                }
                D_001655DC[n] = btlHandoff->groups[i].id;
                n++;
            }
        }
        btlFlags = 0x240000;
        btlStageSetup.pace = (btlOptions[0x53E] & 0x30) >> 4;
        btlStageSetup.count = btlHandoff->count;
        btlStageSetup.kind = btlOptions[0x42A];
    } else {
        file = (*((char *(**)(s32)) memAllocSlot))(0x2000);
        if (!BtlFileLoad(D_00166218, file)) {
            memFree(file);
            return;
        }
        cursor = file;
        UtilReadInt(&cursor, 1);
        UtilReadInt(&cursor, 1);
        D_00161AD8 = UtilReadInt(&cursor, 0);
        UtilReadWord(&cursor, D_00161AE0);
        UtilReadInt(&cursor, 1);
        btlStageSetup.count = UtilReadInt(&cursor, 1);
        btlStageSetup.kind = UtilReadInt(&cursor, 1);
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
        UtilReadInt(&cursor, 1);
        btlStageSetup.unk14[0] = UtilReadInt(&cursor, 1);
        btlStageSetup.unk14[1] = UtilReadInt(&cursor, 1);
        btlStageSetup.unk14[2] = UtilReadInt(&cursor, 1);
        btlStageSetup.unk14[3] = UtilReadInt(&cursor, 1);
        btlStageSetup.unk14[4] = UtilReadInt(&cursor, 1);
        btlStageSetup.unk14[5] = UtilReadInt(&cursor, 1);
        btlStageSetup.unk14[6] = UtilReadInt(&cursor, 1);
        btlStageSetup.unk14[7] = UtilReadInt(&cursor, 1);
        UtilReadInt(&cursor, 1);
        btlStageSetup.unk10[0] = UtilReadInt(&cursor, 1);
        btlStageSetup.unk10[1] = UtilReadInt(&cursor, 1);
        btlStageSetup.unk10[2] = UtilReadInt(&cursor, 1);
        btlStageSetup.unk10[3] = UtilReadInt(&cursor, 1);
        UtilReadInt(&cursor, 1);
        for (i = 0; i < 4; i++) {
            stats = &D_00161C3C[i];
            UtilReadInt(&cursor, 1);
            stats->unk8 = UtilReadInt(&cursor, 1);
            stats->unk3C = UtilReadInt(&cursor, 1);
            stats->unk40 = UtilReadInt(&cursor, 1);
            stats->unk44 = UtilReadInt(&cursor, 1);
            stats->unk48 = UtilReadInt(&cursor, 1);
            stats->unk4C = UtilReadInt(&cursor, 1);
            stats->unk50 = UtilReadInt(&cursor, 1);
            for (j = 0; j < 6; j++) {
                stats->unk54[j] = UtilReadInt(&cursor, 0);
                stats->unk6C[j] = UtilReadInt(&cursor, 0);
            }
            UtilReadInt(&cursor, 1);
        }
        UtilReadInt(&cursor, 1);
        out = btlChrSkills + 0x18;
        for (i = 1; i < 14; i++) {
            for (j = 0; j < 6; j++) {
                out[0] = UtilReadInt(&cursor, 0);
                out[1] = UtilReadInt(&cursor, 0);
                out += 4;
            }
            UtilReadInt(&cursor, 1);
        }
        UtilReadInt(&cursor, 1);
        out = btlEggSpells + 0x48;
        for (i = 1; i < 5; i++) {
            UtilReadInt(&cursor, 1);
            for (k = 0; k < 3; k++) {
                for (j = 0; j < 6; j++) {
                    out[0] = UtilReadInt(&cursor, 0);
                    out[1] = UtilReadInt(&cursor, 0);
                    out += 4;
                }
                UtilReadInt(&cursor, 1);
            }
        }
        for (; i < 11; i++) {
            for (j = 0; j < 18; j++) {
                out[1] = 0;
                out[0] = 0;
                out += 4;
            }
        }
        UtilReadInt(&cursor, 1);
        if (UtilReadInt(&cursor, 1)) {
            do {
                key = UtilReadInt(&cursor, 0);
                id = UtilReadInt(&cursor, 1);
                btlItemCounts[key] = id;
            }
            while (key != 0);
        } else {
            btlOptions[0x24] = 1;
        }
        memFree(file);
        *((s32 *) btlOptions) = 0;
        *((s32 *) (btlOptions + 4)) = 1234567;
        btlOptions[0x53D] = 0xC0;
        *((s32 *) (btlOptions + 0xC)) = 12345;
        *((s32 *) (btlOptions + 8)) = 12345;
        btlOptions[0x23] = 0;
        *((s32 *) (btlOptions + 0x10)) = 0;
        *((s32 *) (btlOptions + 0x14)) = 0;
        *((s32 *) (btlOptions + 0x18)) = 0;
        *((s32 *) (btlOptions + 0x1C)) = 0;
        *((s32 *) (btlOptions + 0x65C)) = 0;
    }
    btlStageSetup.unkC = 0;
}
