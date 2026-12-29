/* Working out a member's figures; alone, built with another compiler (cc 991111). */
#pragma cc 991111-01
#include "common.h"
#include "field_item.h"
#include "field_member.h"
#include "field_skill.h"

extern SetSkillEffect *gSetSkillTable;
extern u8 *gItemTable;

/* puts book item at skill level into a member's slot and adds what the books they wear do to their figures; mode 0 checks the book, 1 only lowers hp, mp and sp to the new maxima, 3 leaves the slots alone */
SaveMember *MemberRecalcStats(SaveMember *m, s16 slot, s16 item, s16 level, s8 mode) {
    ItemRecord *it = (ItemRecord *)gItemTable;
    BookSkillSet *table = gSetSkillBookTable;
    SetSkillEffect *e = gSetSkillTable;
    ItemEquipData *equip;
    s16 hp = m->maxHp;
    s16 mp = m->maxMp;
    s16 sp = m->maxSp;
    s32 i;
    s32 j;
    f32 rate;
    f32 total;

    if (mode == 0) {
        it += item;
        equip = (ItemEquipData *)(gItemTable + it->equip);
        table += equip->effect;
        if (table->skill[level].rank == 0) {
            level = 0;
            item = 0;
        }
    }
    if (mode != 3) {
        m->skillItem[slot] = item;
        m->skillNo[slot] = level;
    }
    for (i = 0; i < m->skillMax; i++) {
        if (m->skillItem[i] != 0) {
            it = (ItemRecord *)gItemTable;
            table = gSetSkillBookTable;
            e = gSetSkillTable;
            it += m->skillItem[i];
            equip = (ItemEquipData *)(gItemTable + it->equip);
            table += equip->effect;
            e += table->skill[m->skillNo[i]].skill;
            rate = 100.0f;
            total = 100.0f;
            for (j = 0; j < (table->skill[m->skillNo[i]].rank - 1); j++) {
                total += e->rankPercent;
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
                if (e->mp != 0) {
                    mp += e->mp * total;
                }
                if (mp < 0) {
                    mp = 0;
                }
                if (mp > 999) {
                    mp = 999;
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
            } else {
                m->maxHp += e->hp * rate;
                if (m->maxHp < 0) {
                    m->maxHp = 0;
                }
                if (m->maxHp > 9999) {
                    m->maxHp = 9999;
                }
                m->maxMp += e->mp * total;
                if (m->maxMp < 0) {
                    m->maxMp = 0;
                }
                if (m->maxMp > 999) {
                    m->maxMp = 999;
                }
                m->maxSp += e->sp * total;
                if (m->maxSp < 0) {
                    m->maxSp = 0;
                }
                if (m->maxSp > 999) {
                    m->maxSp = 999;
                }
                m->str += e->stat[0] * total;
                if (m->str < 0) {
                    m->str = 0;
                }
                if (m->str > 999) {
                    m->str = 999;
                }
                m->sta += e->stat[1] * total;
                if (m->sta < 0) {
                    m->sta = 0;
                }
                if (m->sta > 999) {
                    m->sta = 999;
                }
                m->agi += e->stat[2] * total;
                if (m->agi < 0) {
                    m->agi = 0;
                }
                if (m->agi > 999) {
                    m->agi = 999;
                }
                m->run += e->stat[3] * total;
                if (m->run < 0) {
                    m->run = 0;
                }
                if (m->run > 999) {
                    m->run = 999;
                }
                m->mgp += e->stat[4] * total;
                if (m->mgp < 0) {
                    m->mgp = 0;
                }
                if (m->mgp > 999) {
                    m->mgp = 999;
                }
                m->mrg += e->stat[5] * total;
                if (m->mrg < 0) {
                    m->mrg = 0;
                }
                if (m->mrg > 999) {
                    m->mrg = 999;
                }
                m->resistFire += e->resist[0] * total;
                if (m->resistFire < (-10)) {
                    m->resistFire = -10;
                }
                if (m->resistFire > 10) {
                    m->resistFire = 10;
                }
                m->resistWind += e->resist[1] * total;
                if (m->resistWind < (-10)) {
                    m->resistWind = -10;
                }
                if (m->resistWind > 10) {
                    m->resistWind = 10;
                }
                m->resistEarth += e->resist[2] * total;
                if (m->resistEarth < (-10)) {
                    m->resistEarth = -10;
                }
                if (m->resistEarth > 10) {
                    m->resistEarth = 10;
                }
                m->resistThunder += e->resist[3] * total;
                if (m->resistThunder < (-10)) {
                    m->resistThunder = -10;
                }
                if (m->resistThunder > 10) {
                    m->resistThunder = 10;
                }
                m->resistIce += e->resist[4] * total;
                if (m->resistIce < (-10)) {
                    m->resistIce = -10;
                }
                if (m->resistIce > 10) {
                    m->resistIce = 10;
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
    if (m->mp < 0) {
        m->mp = 0;
    }
    if (m->mp > 999) {
        m->mp = 999;
    }
    if (m->sp < 0) {
        m->sp = 0;
    }
    if (m->sp > 999) {
        m->sp = 999;
    }
    if (mode == 1) {
        if (hp < m->hp) {
            m->hp = hp;
        }
        if (mp < m->mp) {
            m->mp = mp;
        }
        if (sp < m->sp) {
            m->sp = sp;
        }
    } else {
        if (m->maxHp < m->hp) {
            m->hp = m->maxHp;
        }
        if (m->maxMp < m->mp) {
            m->mp = m->maxMp;
        }
        if (m->maxSp < m->sp) {
            m->sp = m->maxSp;
        }
    }
    return m;
}
