/* Score 430: pays out what has been won, the party's totals and each
 * member's gains, all at once or a step a frame. Same size and shape; a few
 * saved registers differ. */
#include "common.h"
#include "slots.h"

typedef struct {
    s16 maxHp;
    s16 maxSp;
    s16 maxMp;
    s16 hp;
    s16 sp;
    s16 mp;
    s16 stat[6];
    u8 pad18;
    u8 shown;
    u8 pad1A[2];
} Gain;

typedef struct {
    u16 flags;
    s32 gold;
    s32 exp;
    s32 points;
    Gain gain[7];
} Purse;

typedef struct {
    s32 unk0;
    s32 gold;
    s32 exp;
    s32 points;
} Party;

typedef struct {
    u8 pad0[0x1C];
    s16 maxHp;
    s16 hp;
    s16 maxSp;
    s16 sp;
    s16 maxMp;
    s16 mp;
    s16 stat[6];
    u8 pad34[0x33];
    u8 flags;
    u8 pad68[4];
} Member;

extern Purse *D_0023A3A8;
extern Party *gSaveData;
extern Member *gMembers;
extern u16 gMenuPage;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 func_001C7298(s32 left);
extern void func_001C9288(Member *member, s16 slot, s32 item, s16 level, s32 mode);

void func_001C72D0(s32 all) {
    Member copy;
    s32 list[8];
    Party *party = gSaveData;
    s32 count;
    s32 i;
    s32 who;
    s32 n;
    Member *m;
    Gain *g;
    if ((D_0023A3A8 == 0) || ((gMenuPage & 0xF000) == 0xE000)) {
        return;
    }
    if (all) {
        for (i = 0; i < gMenuMemberCount; i++) {
            D_0023A3A8->gain[gMenuMembers[i]].shown = 0;
        }
    }
    if (D_0023A3A8->flags == 0) {
        return;
    }
    if (all) {
        if (D_0023A3A8->gold != 0) {
            party->gold += D_0023A3A8->gold;
            D_0023A3A8->gold = 0;
        }
        if (D_0023A3A8->exp != 0) {
            party->exp += D_0023A3A8->exp;
            D_0023A3A8->exp = 0;
        }
        if (D_0023A3A8->points != 0) {
            party->points += D_0023A3A8->points;
            D_0023A3A8->points = 0;
        }
    } else {
        if (D_0023A3A8->gold != 0) {
            n = func_001C7298((s32) __builtin_fabsf(D_0023A3A8->gold));
            if (D_0023A3A8->gold > 0) {
                party->gold += n;
                D_0023A3A8->gold -= n;
            } else
                if (D_0023A3A8->gold < 0) {
                party->gold -= n;
                D_0023A3A8->gold += n;
            }
        }
        if (D_0023A3A8->exp != 0) {
            n = func_001C7298((s32) __builtin_fabsf(D_0023A3A8->exp));
            party->exp += n;
            D_0023A3A8->exp -= n;
        }
        if (D_0023A3A8->points != 0) {
            n = func_001C7298((s32) __builtin_fabsf(D_0023A3A8->points));
            party->points += n;
            D_0023A3A8->points -= n;
        }
    }
    if (party->gold > 9999999) {
        party->gold = 9999999;
        D_0023A3A8->gold = 0;
    }
    if (party->exp > 99999) {
        party->exp = 99999;
        D_0023A3A8->exp = 0;
    }
    if (party->points > 99999) {
        party->points = 99999;
        D_0023A3A8->points = 0;
    }
    if (((D_0023A3A8->gold != 0) || (D_0023A3A8->exp != 0)) || (D_0023A3A8->points != 0)) {
        D_0023A3A8->flags |= 0x80;
    } else {
        D_0023A3A8->flags &= ~0x80;
    }
    if (!(D_0023A3A8->flags & 0x7F)) {
        return;
    }
    count = gMenuMemberCount;
    for (i = 0; i < gMenuMemberCount; i++) {
        list[i] = gMenuMembers[i];
        if (gMenuMembers[i] == 3) {
            list[gMenuMemberCount] = 6;
            count++;
        }
    }
    for (i = 0; i < count; i++) {
        who = list[i];
        m = gMembers;
        m += who;
        g = &D_0023A3A8->gain[who];
        if (all) {
            if (g->stat[0] != 0) {
                m->stat[0] += g->stat[0];
                g->stat[0] = 0;
            }
            if (g->stat[1] != 0) {
                m->stat[1] += g->stat[1];
                g->stat[1] = 0;
            }
            if (g->stat[2] != 0) {
                m->stat[2] += g->stat[2];
                g->stat[2] = 0;
            }
            if (g->stat[3] != 0) {
                m->stat[3] += g->stat[3];
                g->stat[3] = 0;
            }
            if (g->stat[4] != 0) {
                m->stat[4] += g->stat[4];
                g->stat[4] = 0;
            }
            if (g->stat[5] != 0) {
                m->stat[5] += g->stat[5];
                g->stat[5] = 0;
            }
            if (g->maxHp != 0) {
                m->maxHp += g->maxHp;
                g->maxHp = 0;
            }
            if (g->maxSp != 0) {
                m->maxSp += g->maxSp;
                g->maxSp = 0;
            }
            if (g->maxMp != 0) {
                m->maxMp += g->maxMp;
                g->maxMp = 0;
            }
            if (!(m->flags & 0x80)) {
                if (g->hp != 0) {
                    m->hp += g->hp;
                    g->hp = 0;
                }
                if (g->sp != 0) {
                    m->sp += g->sp;
                    g->sp = 0;
                }
                if (g->mp != 0) {
                    m->mp += g->mp;
                    g->mp = 0;
                }
            }
            D_0023A3A8->flags &= ~(1 << who);
        } else {
            if (g->stat[0] != 0) {
                n = func_001C7298((s32) __builtin_fabsf(g->stat[0]));
                m->stat[0] += n;
                g->stat[0] -= n;
            }
            if (g->stat[1] != 0) {
                n = func_001C7298((s32) __builtin_fabsf(g->stat[1]));
                m->stat[1] += n;
                g->stat[1] -= n;
            }
            if (g->stat[2] != 0) {
                n = func_001C7298((s32) __builtin_fabsf(g->stat[2]));
                m->stat[2] += n;
                g->stat[2] -= n;
            }
            if (g->stat[3] != 0) {
                n = func_001C7298((s32) __builtin_fabsf(g->stat[3]));
                m->stat[3] += n;
                g->stat[3] -= n;
            }
            if (g->stat[4] != 0) {
                n = func_001C7298((s32) __builtin_fabsf(g->stat[4]));
                m->stat[4] += n;
                g->stat[4] -= n;
            }
            if (g->stat[5] != 0) {
                n = func_001C7298((s32) __builtin_fabsf(g->stat[5]));
                m->stat[5] += n;
                g->stat[5] -= n;
            }
            if (g->maxHp != 0) {
                n = func_001C7298((s32) __builtin_fabsf(g->maxHp));
                m->maxHp += n;
                g->maxHp -= n;
            }
            if (g->maxSp != 0) {
                n = func_001C7298((s32) __builtin_fabsf(g->maxSp));
                m->maxSp += n;
                g->maxSp -= n;
            }
            if (g->maxMp != 0) {
                n = func_001C7298((s32) __builtin_fabsf(g->maxMp));
                m->maxMp += n;
                g->maxMp -= n;
            }
            if (!(m->flags & 0x80)) {
                if (g->hp != 0) {
                    n = func_001C7298((s32) __builtin_fabsf(g->hp));
                    m->hp += n;
                    g->hp -= n;
                }
                if (g->sp != 0) {
                    n = func_001C7298((s32) __builtin_fabsf(g->sp));
                    m->sp += n;
                    g->sp -= n;
                }
                if (g->mp != 0) {
                    n = func_001C7298((s32) __builtin_fabsf(g->mp));
                    m->mp += n;
                    g->mp -= n;
                }
            }
        }
        if (m->stat[0] > 999) {
            m->stat[0] = 999;
            g->stat[0] = 0;
        }
        if (m->stat[1] > 999) {
            m->stat[1] = 999;
            g->stat[1] = 0;
        }
        if (m->stat[2] > 999) {
            m->stat[2] = 999;
            g->stat[2] = 0;
        }
        if (m->stat[3] > 999) {
            m->stat[3] = 999;
            g->stat[3] = 0;
        }
        if (m->stat[4] > 999) {
            m->stat[4] = 999;
            g->stat[4] = 0;
        }
        if (m->stat[5] > 999) {
            m->stat[5] = 999;
            g->stat[5] = 0;
        }
        if (m->maxHp > 9999) {
            m->maxHp = 9999;
            g->maxHp = 0;
        }
        if (m->maxSp > 999) {
            m->maxSp = 999;
            g->maxSp = 0;
        }
        if (m->maxMp > 999) {
            m->maxMp = 999;
            g->maxMp = 0;
        }
        if (m->hp > 9999) {
            m->hp = 9999;
            g->hp = 0;
        }
        if (m->sp > 999) {
            m->sp = 999;
            g->sp = 0;
        }
        if (m->mp > 999) {
            m->mp = 999;
            g->mp = 0;
        }
        memcpy(&copy, m, sizeof(Member));
        func_001C9288(&copy, 0, 0, 0, 3);
        if (m->hp > copy.maxHp) {
            m->hp = copy.maxHp;
            g->hp = 0;
        }
        if (m->sp > copy.maxSp) {
            m->sp = copy.maxSp;
            g->sp = 0;
        }
        if (m->mp > copy.maxMp) {
            m->mp = copy.maxMp;
            g->mp = 0;
        }
        if ((((((((((((g->stat[0] != 0) || (g->stat[1] != 0)) || (g->stat[2] != 0)) || (g->stat[3] != 0)) || (g->stat[4] != 0)) || (g->stat[5] != 0)) || (g->maxHp != 0)) || (g->maxSp != 0)) || (g->maxMp != 0)) || (g->hp != 0)) || (g->sp != 0)) || (g->mp != 0)) {
            D_0023A3A8->flags |= 1 << who;
        } else {
            D_0023A3A8->flags &= ~(1 << who);
        }
    }
}
