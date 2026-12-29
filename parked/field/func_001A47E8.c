/* PARKED near score 640-1100: registers only in the loops, plus two
 * instructions the disc has in the prologue and the party loops. */
#include "common.h"

typedef struct  {
    u8 pad0[0x3A];
    s8 type;
    u8 pad3B[9];
    u32 skill;
    u8 pad48[8];
} Item;
typedef struct  {
    u8 pad0[0x4A];
    s16 weapon;
    u8 pad4C;
    s8 skill[6];
    s8 slot[6];
    u8 pad59[0x13];
} Member;
typedef struct  {
    u8 pad0[0x24];
    s8 count[0x320];
} Save;
extern s32 D_00246900;
extern s32 gOwnedSetSkillCount;
extern Save *gSaveData;
extern Item *mapModelTable;
extern Member *gMembers;
extern s32 gMenuMemberCount[];
extern s32 gMenuMembers[];
extern s32 D_2468C0[];
extern s32 D_2468E0[];
extern s32 gOwnedSetSkillIds[];
extern s32 D_246930[10][8];

void MenuSortInts();

void MenuBuildOwnedSetSkills(void) {
    Item *item;
    Save *save;
    s32 *weapon;
    s32 i;
    s32 *skill;
    s32 j;
    s32 k;
    gOwnedSetSkillCount = 0;
    D_00246900 = 0;
    skill = gOwnedSetSkillIds;
    weapon = D_2468C0;
    save = gSaveData;
    item = mapModelTable;
    ((s32 (*)(void *, s32, s32)) (*((s32 *) 0x10199C)))(D_2468C0, 0, 0x20);
    ((void (*)(void *, s32, s32)) (*((s32 *) 0x10199C)))(D_2468E0, -1, 0x20);
    ((void (*)(void *, s32, s32)) (*((s32 *) 0x10199C)))(gOwnedSetSkillIds, 0, 0x28);
    ((void (*)(void *, s32, s32)) (*((s32 *) 0x10199C)))(D_246930, -1, 0x140);
    for (i = 0; i < 0x320; i++, item++) {
        if (save->count[i] != 0) {
            if ((item->type == 9) && (D_00246900 < 8)) {
                *(weapon++) = i;
                D_00246900++;
            }
            if (((item->type == 0xC) && (gOwnedSetSkillCount < 8)) && (item->skill != 0xFFFFFFFF)) {
                *(skill++) = i;
                gOwnedSetSkillCount++;
            }
        }
    }
    for (i = 0, k = 0; i < gMenuMemberCount[0]; i++, k++) {
        s16 id = gMembers[gMenuMembers[k]].weapon;
        if ((id != 0) && (D_00246900 < 8)) {
            *(weapon++) = id;
            D_00246900++;
        }
    }
    {
        Member *m = gMembers;
        for (i = 0; i < 7; i++, m++) {
            for (j = 0; j < 6; j++) {
                for (k = 0; k < 10; k++) {
                    if ((m->skill[j] == gOwnedSetSkillIds[k]) && (m->skill[j] != 0)) {
                        D_246930[k][(((union { __typeof__(m->slot[j]) v; char b; } *) &(m->slot[j]))->v)] = i;
                    }
                }
            }
        }
    }
    MenuSortInts(D_00246900, D_2468C0, j);
    MenuSortInts(gOwnedSetSkillCount, gOwnedSetSkillIds);
    for (i = 0, k = 0; i < gMenuMemberCount[0]; i++, k++) {
        if (gMembers[gMenuMembers[k]].weapon != 0) {
            long id = gMembers[gMenuMembers[k]].weapon;
            for (j = 0; j < D_00246900; j++) {
                if (id == D_2468C0[j]) {
                    do {
                        D_2468E0[j] = gMenuMembers[k];
                    }
                    while (0);
                }
            }
        }
    }
}
