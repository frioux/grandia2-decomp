#pragma cc 991111-01
#include "common.h"

typedef struct {
    u8 pad0[0x44];
    u32 skill;
    u8 pad48[8];
} Item;

typedef struct {
    u8 pad0[0x1A];
    u8 table;
    u8 pad1B;
} Skill;

typedef struct {
    s8 level[6][4];
} SkillTable;

typedef struct {
    u8 pad0[0x14];
    s16 hp;
    s16 sp;
    s16 mp;
    s16 stat[6];
    s8 bonus[5];
    u8 pad2B[0x13];
    s16 hpRate;
    u8 pad40[0x28];
} Effect;

typedef struct {
    u8 pad0[0x1C];
    s16 maxHp;
    s16 hp;
    s16 maxSp;
    s16 sp;
    s16 maxMp;
    s16 mp;
    s16 stat[6];
    u8 pad34[0x18];
    s8 count;
    s8 item[6];
    s8 level[6];
    s8 bonus[5];
} Member;

extern Item *gItemTable;
extern SkillTable *gSetSkillBookTable;
extern Effect *gSetSkillTable;

Member *MemberRecalcStats(Member *m, s16 slot, s16 item, s16 level, s8 mode) {
    Item *it = gItemTable;
    SkillTable *table = gSetSkillBookTable;
    Effect *e = gSetSkillTable;
    Skill *skill;
    s16 hp = m->maxHp;
    s16 sp = m->maxSp;
    s16 mp = m->maxMp;
    s32 i;
    s32 j;
    f32 rate;
    f32 total;

    if (mode == 0) {
        it += item;
        skill = (Skill *) ((u8 *) gItemTable + it->skill);
        table += skill->table;
        if (table->level[level][1] == 0) {
            level = 0;
            item = 0;
        }
    }
    if (mode != 3) {
        m->item[slot] = item;
        m->level[slot] = level;
    }
    for (i = 0; i < m->count; i++) {
        if (m->item[i] != 0) {
            it = gItemTable;
            table = gSetSkillBookTable;
            e = gSetSkillTable;
            it += m->item[i];
            skill = (Skill *) ((u8 *) gItemTable + it->skill);
            table += skill->table;
            e += table->level[m->level[i]][0];
            rate = 100.0f;
            total = 100.0f;
            for (j = 0; j < (table->level[m->level[i]][1] - 1); j++) {
                total += e->hpRate;
                rate += rate;
            }
            total /= 100.0f;
            rate /= 100.0f;
            if (mode == 1) {
                if (e->hp != 0) {
                    hp += e->hp * rate;
                }
                if (hp < 0) {
                    hp = 0;
                }
                if (hp > 9999) {
                    hp = 9999;
                }
                if (e->sp != 0) {
                    sp += e->sp * total;
                }
                if (sp < 0) {
                    sp = 0;
                }
                if (sp > 999) {
                    sp = 999;
                }
                if (e->mp != 0) {
                    mp += e->mp * total;
                }
                if (mp < 0) {
                    mp = 0;
                }
                if (mp > 999) {
                    mp = 999;
                }
            } else {
                m->maxHp += e->hp * rate;
                if (m->maxHp < 0) {
                    m->maxHp = 0;
                }
                if (m->maxHp > 9999) {
                    m->maxHp = 9999;
                }
                m->maxSp += e->sp * total;
                if (m->maxSp < 0) {
                    m->maxSp = 0;
                }
                if (m->maxSp > 999) {
                    m->maxSp = 999;
                }
                m->maxMp += e->mp * total;
                if (m->maxMp < 0) {
                    m->maxMp = 0;
                }
                if (m->maxMp > 999) {
                    m->maxMp = 999;
                }
                m->stat[0] += e->stat[0] * total;
                if (m->stat[0] < 0) {
                    m->stat[0] = 0;
                }
                if (m->stat[0] > 999) {
                    m->stat[0] = 999;
                }
                m->stat[1] += e->stat[1] * total;
                if (m->stat[1] < 0) {
                    m->stat[1] = 0;
                }
                if (m->stat[1] > 999) {
                    m->stat[1] = 999;
                }
                m->stat[2] += e->stat[2] * total;
                if (m->stat[2] < 0) {
                    m->stat[2] = 0;
                }
                if (m->stat[2] > 999) {
                    m->stat[2] = 999;
                }
                m->stat[3] += e->stat[3] * total;
                if (m->stat[3] < 0) {
                    m->stat[3] = 0;
                }
                if (m->stat[3] > 999) {
                    m->stat[3] = 999;
                }
                m->stat[4] += e->stat[4] * total;
                if (m->stat[4] < 0) {
                    m->stat[4] = 0;
                }
                if (m->stat[4] > 999) {
                    m->stat[4] = 999;
                }
                m->stat[5] += e->stat[5] * total;
                if (m->stat[5] < 0) {
                    m->stat[5] = 0;
                }
                if (m->stat[5] > 999) {
                    m->stat[5] = 999;
                }
                m->bonus[0] += e->bonus[0] * total;
                if (m->bonus[0] < (-10)) {
                    m->bonus[0] = -10;
                }
                if (m->bonus[0] > 10) {
                    m->bonus[0] = 10;
                }
                m->bonus[1] += e->bonus[1] * total;
                if (m->bonus[1] < (-10)) {
                    m->bonus[1] = -10;
                }
                if (m->bonus[1] > 10) {
                    m->bonus[1] = 10;
                }
                m->bonus[2] += e->bonus[2] * total;
                if (m->bonus[2] < (-10)) {
                    m->bonus[2] = -10;
                }
                if (m->bonus[2] > 10) {
                    m->bonus[2] = 10;
                }
                m->bonus[3] += e->bonus[3] * total;
                if (m->bonus[3] < (-10)) {
                    m->bonus[3] = -10;
                }
                if (m->bonus[3] > 10) {
                    m->bonus[3] = 10;
                }
                m->bonus[4] += e->bonus[4] * total;
                if (m->bonus[4] < (-10)) {
                    m->bonus[4] = -10;
                }
                if (m->bonus[4] > 10) {
                    m->bonus[4] = 10;
                }
            }
        }
    }
    if (m->hp < 0) {
        m->hp = 0;
    }
    if (m->hp > 9999) {
        m->hp = 9999;
    }
    if (m->sp < 0) {
        m->sp = 0;
    }
    if (m->sp > 999) {
        m->sp = 999;
    }
    if (m->mp < 0) {
        m->mp = 0;
    }
    if (m->mp > 999) {
        m->mp = 999;
    }
    if (mode == 1) {
        if (hp < m->hp) {
            m->hp = hp;
        }
        if (sp < m->sp) {
            m->sp = sp;
        }
        if (mp < m->mp) {
            m->mp = mp;
        }
    } else {
        if (m->maxHp < m->hp) {
            m->hp = m->maxHp;
        }
        if (m->maxSp < m->sp) {
            m->sp = m->maxSp;
        }
        if (m->maxMp < m->mp) {
            m->mp = m->maxMp;
        }
    }
    return m;
}
