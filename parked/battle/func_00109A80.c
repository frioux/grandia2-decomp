/* Parked: score 5830. Loads a battle's setup; the loops keep other registers. */
#include "common.h"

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
extern volatile u32 D_00108040;
extern s32 D_00161800;
extern Request00109A80 *D_00161804;
extern u8 D_00164F50[];
extern u8 D_00164F74[];
extern Setup00109A80 D_001655C8;
extern u8 D_001655D8[];
extern u8 D_001655DC[];
extern s32 D_001656E0;
extern s32 D_001657AC;
extern s32 D_001657B0;
extern Stats00109A80 D_00161C3C[];
extern char D_00166218[];
extern s32 D_00161AD8;
extern char D_00161AE0[];
extern u8 *D_00161AF4;
extern u8 *D_00161AFC;
extern s32 func_00144890(char *name, void *buffer);
extern s32 func_00109890();
extern void func_00109988(char **cursor, char *out);

void func_00109A80(void) {
    char *cursor;
    char *file;
    Stats00109A80 *stats;
    u8 *out;
    s32 id;
    s32 key;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    D_001657AC = 0;
    D_001656E0 = 0;
    D_001657B0 = 0;
    if (D_00161800 != 0) {
        *((Save00109A80 *) D_00164F50) = *D_00161804->save;
        for (i = 0; i < 4; i++) {
            D_001655C8.unk10[i] = 0;
        }
        for (i = 0; i < 8; i++) {
            D_001655C8.unk14[i] = 0;
        }
        for (i = 0; i < D_00161804->allyCount; i++) {
            D_001655D8[i] = D_00161804->allies[i].id;
        }
        n = 0;
        for (i = 0; i < D_00161804->groupCount; i++) {
            for (j = 0; j < D_00161804->groups[i].count; j++) {
                if (D_00161804->groups[i].id >= 0xC9) {
                    D_00161804->groups[i].id -= 100;
                    D_001656E0 = 1;
                }
                switch (D_00161804->groups[i].id) {
                    case 0x6A:
                        D_00161804->groups[i].id = 0x11;
                        D_001657AC = 1;
                        D_001657B0 = 0x2F;
                        break;
                    case 0x6B:
                        D_00161804->groups[i].id = 0x3A;
                        D_001657AC = 1;
                        break;
                    case 0x6C:
                        D_00161804->groups[i].id = 0x1A;
                        D_001657AC = 1;
                        break;
                }
                D_001655DC[n] = D_00161804->groups[i].id;
                n++;
            }
        }
        D_00108040 = 0x240000;
        D_001655C8.pace = (D_00164F50[0x53E] & 0x30) >> 4;
        D_001655C8.count = D_00161804->count;
        D_001655C8.kind = D_00164F50[0x42A];
    } else {
        file = (*((char *(**)(s32)) 0x1017A8))(0x2000);
        if (!func_00144890(D_00166218, file)) {
            (*((void (**)(void *)) 0x101798))(file);
            return;
        }
        cursor = file;
        func_00109890(&cursor, 1);
        func_00109890(&cursor, 1);
        D_00161AD8 = func_00109890(&cursor, 0);
        func_00109988(&cursor, D_00161AE0);
        func_00109890(&cursor, 1);
        D_001655C8.count = func_00109890(&cursor, 1);
        D_001655C8.kind = func_00109890(&cursor, 1);
        D_001655C8.pace = func_00109890(&cursor, 1);
        D_00108040 = 0x40000;
        if (func_00109890(&cursor, 1)) {
            D_00108040 |= 0x200000;
        }
        if (func_00109890(&cursor, 1)) {
            D_00108040 |= 0x400000;
        }
        if (func_00109890(&cursor, 1)) {
            D_00108040 |= 0x800000;
        }
        if (!func_00109890(&cursor, 1)) {
            D_00108040 |= 0x100000;
        }
        func_00109890(&cursor, 1);
        func_00109890(&cursor, 1);
        D_001655C8.unk14[0] = func_00109890(&cursor, 1);
        D_001655C8.unk14[1] = func_00109890(&cursor, 1);
        D_001655C8.unk14[2] = func_00109890(&cursor, 1);
        D_001655C8.unk14[3] = func_00109890(&cursor, 1);
        D_001655C8.unk14[4] = func_00109890(&cursor, 1);
        D_001655C8.unk14[5] = func_00109890(&cursor, 1);
        D_001655C8.unk14[6] = func_00109890(&cursor, 1);
        D_001655C8.unk14[7] = func_00109890(&cursor, 1);
        func_00109890(&cursor, 1);
        D_001655C8.unk10[0] = func_00109890(&cursor, 1);
        D_001655C8.unk10[1] = func_00109890(&cursor, 1);
        D_001655C8.unk10[2] = func_00109890(&cursor, 1);
        D_001655C8.unk10[3] = func_00109890(&cursor, 1);
        func_00109890(&cursor, 1);
        for (i = 0; i < 4; i++) {
            stats = &D_00161C3C[i];
            func_00109890(&cursor, 1);
            stats->unk8 = func_00109890(&cursor, 1);
            stats->unk3C = func_00109890(&cursor, 1);
            stats->unk40 = func_00109890(&cursor, 1);
            stats->unk44 = func_00109890(&cursor, 1);
            stats->unk48 = func_00109890(&cursor, 1);
            stats->unk4C = func_00109890(&cursor, 1);
            stats->unk50 = func_00109890(&cursor, 1);
            for (j = 0; j < 6; j++) {
                stats->unk54[j] = func_00109890(&cursor, 0);
                stats->unk6C[j] = func_00109890(&cursor, 0);
            }
            func_00109890(&cursor, 1);
        }
        func_00109890(&cursor, 1);
        out = D_00161AFC + 0x18;
        for (i = 1; i < 14; i++) {
            for (j = 0; j < 6; j++) {
                out[0] = func_00109890(&cursor, 0);
                out[1] = func_00109890(&cursor, 0);
                out += 4;
            }
            func_00109890(&cursor, 1);
        }
        func_00109890(&cursor, 1);
        out = D_00161AF4 + 0x48;
        for (i = 1; i < 5; i++) {
            func_00109890(&cursor, 1);
            for (k = 0; k < 3; k++) {
                for (j = 0; j < 6; j++) {
                    out[0] = func_00109890(&cursor, 0);
                    out[1] = func_00109890(&cursor, 0);
                    out += 4;
                }
                func_00109890(&cursor, 1, func_00109890(&cursor, 0));
            }
        }
        for (; i < 11; i++) {
            for (j = 0; j < 18; j++) {
                out[1] = 0;
                out[0] = 0;
                out += 4;
            }
        }
        func_00109890(&cursor, 1);
        if (func_00109890(&cursor, 1)) {
            do {
                key = func_00109890(&cursor, 0);
                id = func_00109890(&cursor, 1);
                D_00164F74[key] = id;
            }
            while (key != 0);
        } else {
            D_00164F50[0x24] = 1;
        }
        (*((void (**)(void *)) 0x101798))(file);
        *((s32 *) D_00164F50) = 0;
        *((s32 *) (D_00164F50 + 4)) = 1234567;
        D_00164F50[0x53D] = 0xC0;
        *((s32 *) (D_00164F50 + 0xC)) = 12345;
        *((s32 *) (D_00164F50 + 8)) = 12345;
        D_00164F50[0x23] = 0;
        *((s32 *) (D_00164F50 + 0x10)) = 0;
        *((s32 *) (D_00164F50 + 0x14)) = 0;
        *((s32 *) (D_00164F50 + 0x18)) = 0;
        *((s32 *) (D_00164F50 + 0x1C)) = 0;
        *((s32 *) (D_00164F50 + 0x65C)) = 0;
    }
    D_001655C8.unkC = 0;
}
