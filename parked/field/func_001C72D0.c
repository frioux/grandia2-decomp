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

extern Purse *gMenuPartyChanges;
extern Party *gSaveData;
extern Member *gMembers;
extern u16 gMenuPage;
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern s32 Pow10Floor(s32 left);
extern void MemberRecalcStats(Member *member, s16 slot, s32 item, s16 level, s32 mode);

void MenuApplyPartyChanges(s32 all) {
    Member copy;
    s32 list[8];
    Party *party = gSaveData;
    s32 count;
    s32 i;
    s32 who;
    s32 n;
    Member *m;
    Gain *g;
    if ((gMenuPartyChanges == 0) || ((gMenuPage & 0xF000) == 0xE000)) {
        return;
    }
    if (all) {
        for (i = 0; i < gMenuMemberCount; i++) {
            gMenuPartyChanges->gain[gMenuMembers[i]].shown = 0;
        }
    }
    if (gMenuPartyChanges->flags == 0) {
        return;
    }
    if (all) {
        if (gMenuPartyChanges->gold != 0) {
            party->gold += gMenuPartyChanges->gold;
            gMenuPartyChanges->gold = 0;
        }
        if (gMenuPartyChanges->exp != 0) {
            party->exp += gMenuPartyChanges->exp;
            gMenuPartyChanges->exp = 0;
        }
        if (gMenuPartyChanges->points != 0) {
            party->points += gMenuPartyChanges->points;
            gMenuPartyChanges->points = 0;
        }
    } else {
        if (gMenuPartyChanges->gold != 0) {
            n = Pow10Floor((s32) __builtin_fabsf(gMenuPartyChanges->gold));
            if (gMenuPartyChanges->gold > 0) {
                party->gold += n;
                gMenuPartyChanges->gold -= n;
            } else
                if (gMenuPartyChanges->gold < 0) {
                party->gold -= n;
                gMenuPartyChanges->gold += n;
            }
        }
        if (gMenuPartyChanges->exp != 0) {
            n = Pow10Floor((s32) __builtin_fabsf(gMenuPartyChanges->exp));
            party->exp += n;
            gMenuPartyChanges->exp -= n;
        }
        if (gMenuPartyChanges->points != 0) {
            n = Pow10Floor((s32) __builtin_fabsf(gMenuPartyChanges->points));
            party->points += n;
            gMenuPartyChanges->points -= n;
        }
    }
    if (party->gold > 9999999) {
        party->gold = 9999999;
        gMenuPartyChanges->gold = 0;
    }
    if (party->exp > 99999) {
        party->exp = 99999;
        gMenuPartyChanges->exp = 0;
    }
    if (party->points > 99999) {
        party->points = 99999;
        gMenuPartyChanges->points = 0;
    }
    if (((gMenuPartyChanges->gold != 0) || (gMenuPartyChanges->exp != 0)) || (gMenuPartyChanges->points != 0)) {
        gMenuPartyChanges->flags |= 0x80;
    } else {
        gMenuPartyChanges->flags &= ~0x80;
    }
    if (!(gMenuPartyChanges->flags & 0x7F)) {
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
        g = &gMenuPartyChanges->gain[who];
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
            gMenuPartyChanges->flags &= ~(1 << who);
        } else {
            if (g->stat[0] != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->stat[0]));
                m->stat[0] += n;
                g->stat[0] -= n;
            }
            if (g->stat[1] != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->stat[1]));
                m->stat[1] += n;
                g->stat[1] -= n;
            }
            if (g->stat[2] != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->stat[2]));
                m->stat[2] += n;
                g->stat[2] -= n;
            }
            if (g->stat[3] != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->stat[3]));
                m->stat[3] += n;
                g->stat[3] -= n;
            }
            if (g->stat[4] != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->stat[4]));
                m->stat[4] += n;
                g->stat[4] -= n;
            }
            if (g->stat[5] != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->stat[5]));
                m->stat[5] += n;
                g->stat[5] -= n;
            }
            if (g->maxHp != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->maxHp));
                m->maxHp += n;
                g->maxHp -= n;
            }
            if (g->maxSp != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->maxSp));
                m->maxSp += n;
                g->maxSp -= n;
            }
            if (g->maxMp != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->maxMp));
                m->maxMp += n;
                g->maxMp -= n;
            }
            if (!(m->flags & 0x80)) {
                if (g->hp != 0) {
                    n = Pow10Floor((s32) __builtin_fabsf(g->hp));
                    m->hp += n;
                    g->hp -= n;
                }
                if (g->sp != 0) {
                    n = Pow10Floor((s32) __builtin_fabsf(g->sp));
                    m->sp += n;
                    g->sp -= n;
                }
                if (g->mp != 0) {
                    n = Pow10Floor((s32) __builtin_fabsf(g->mp));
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
        MemberRecalcStats(&copy, 0, 0, 0, 3);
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
            gMenuPartyChanges->flags |= 1 << who;
        } else {
            gMenuPartyChanges->flags &= ~(1 << who);
        }
    }
}
