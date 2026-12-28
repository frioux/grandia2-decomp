/* Parked: score 1000. The first loop walks from another base and the drop loop takes other registers. */
#include "common.h"

typedef struct  {
    u8 pad0[0x1E];
    u16 hp;
    u8 pad20[2];
    u16 stat22;
    u8 pad24[2];
    u16 stat26;
    u8 pad28[0x18];
    u16 stat40[6];
    u8 pad4C[0x1B];
    u8 state;
    u8 special;
} Member0010A540;
typedef struct  {
    s32 id;
    u8 pad4[0xC];
    Member0010A540 *member;
} Kind0010A540;
typedef struct  {
    u8 pad0[0x48];
    s32 state;
    u8 pad4C[0xD4];
    Kind0010A540 *kind;
    u8 pad124[0x10];
    u16 hp;
    u8 pad136[6];
    u16 stat22;
    u8 pad13E[6];
    u16 stat26;
    u8 pad146[0x1A];
    u16 stat160;
    u8 pad162[2];
    u16 stat164;
    u8 pad166[2];
    u16 stat168;
    u8 pad16A[2];
    u16 stat16C;
    u8 pad16E[2];
    u16 stat170;
    u8 pad172[2];
    u16 stat174;
    u8 pad176[0x4A];
    u32 status;
    u8 pad1C4[0x24];
    u8 special;
    u8 pad1E9[0x6B];
} Unit0010A540;
typedef struct  {
    s32 id;
    s32 left;
    u8 pad8[0x18];
} Quota0010A540;
typedef struct  {
    s32 pad0[9];
    s8 items[0x100];
    s32 pad124[0x14E];
    f32 gauge;
    s32 pad660[6];
} Save0010A540;
typedef struct  {
    u8 pad0[0x34];
    s32 quotaCount;
    Quota0010A540 quota[14];
    u8 pad1F8[0x10];
    Save0010A540 *save;
} Party0010A540;
typedef struct  {
    s32 count;
    s32 item;
} Drop0010A540;
typedef struct  {
    u8 pad0[0x10];
    Drop0010A540 drops[8];
} Spoils0010A540;
typedef struct  {
    f32 gauge;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Gauge0010A540;
extern Unit0010A540 D_00161B18[];
extern Party0010A540 *D_00161804;
extern s8 D_00164F74[];
extern s32 D_00164AD8[4];
extern s32 D_00165640;
extern Spoils0010A540 D_00165680;
extern Gauge0010A540 D_001656D0;
extern Save0010A540 D_00164F50;
extern void func_0010A8F0(void);

void func_0010A540(void) {
    Unit0010A540 *unit;
    Member0010A540 *member;
    s32 id;
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        if (D_00161B18[i].state > 0) {
            member = D_00161B18[i].kind->member;
            member->hp = D_00161B18[i].hp;
            member->stat22 = D_00161B18[i].stat22;
            member->stat26 = D_00161B18[i].stat26;
            member->stat40[0] = D_00161B18[i].stat160;
            member->stat40[1] = D_00161B18[i].stat164;
            member->stat40[2] = D_00161B18[i].stat168;
            member->stat40[3] = D_00161B18[i].stat16C;
            member->stat40[4] = D_00161B18[i].stat170;
            member->stat40[5] = D_00161B18[i].stat174;
            member->state = D_00161B18[i].status & (~0xE);
            member->special = D_00161B18[i].special;
        }
    }
    for (i = 4, unit = &D_00161B18[4]; i < 12; i++, unit++) {
        if (unit->state == 1) {
            id = unit->kind->id;
            for (j = 0; j < D_00161804->quotaCount; j++) {
                if ((id == D_00161804->quota[j].id) && (D_00161804->quota[j].left > 0)) {
                    break;
                }
            }
            if (j < D_00161804->quotaCount) {
                D_00161804->quota[j].left--;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (D_00164AD8[i] > 0) {
            *(&D_00164F74[D_00164AD8[i]]) += 1;
            if ((*(&D_00164F74[D_00164AD8[i]])) < 0) {
                *(&D_00164F74[D_00164AD8[i]]) = 0;
            } else
                if ((*(&D_00164F74[D_00164AD8[i]])) > 99) {
                *(&D_00164F74[D_00164AD8[i]]) = 99;
            }
            ;
            D_00164AD8[i] = 0;
        }
    }
    if (D_00165640 == 2) {
        for (i = 0; (i < 8) && (D_00165680.drops[i].count != 0); i++) {
            do {
            }
            while (0);
            *(&D_00164F50.items[D_00165680.drops[i].item]) += D_00165680.drops[i].count;
            if ((*(&D_00164F50.items[D_00165680.drops[i].item])) < 0) {
                *(&D_00164F50.items[D_00165680.drops[i].item]) = 0;
            } else
                if ((*(&D_00164F50.items[D_00165680.drops[i].item])) > 99) {
                *(&D_00164F50.items[D_00165680.drops[i].item]) = 99;
            }
            ;
        }
    }
    if ((D_001656D0.unk8 > 0) || (D_001656D0.unkC != 0)) {
        do {
            D_00164F50.gauge = 0;
        }
        while (0);
    } else {
        D_00164F50.gauge = D_001656D0.gauge;
    }
    *D_00161804->save = D_00164F50;
    if (D_00165640 == 2) {
        func_0010A8F0();
    }
}
