/* What a member wears: taking it off, putting it on, and working out the figures
 * that come of it and of the set skills. */
#include "common.h"
#include "field_item.h"
#include "field_member.h"
#include "field_save.h"
#include "field_skill.h"

extern ItemRecord *gItemTable;
extern SetSkillEffect *gSetSkillTable;

SaveMember *MemberEquip(SaveMember *m, s8 slot, s16 item, s8 mode);
SaveMember *MemberRecalcStats(SaveMember *m, s16 slot, s16 item, s16 level, s8 mode);

/* takes off the weapon to accessory (mode 1) or accessory and egg (mode 2) of a member,
 * and unless mode is 0 the set skills their books no longer allow */
void MemberUnequipSlots(s32 mode, s32 index) {
    SaveMember *p = gMembers;
    s32 i;

    p += index;
    switch (mode) {
    case 1:
        for (i = 1; i < 6; i++) {
            p = MemberEquip(p, i, 0, 1);
        }
        break;
    case 2:
        for (i = 4; i < 6; i++) {
            p = MemberEquip(p, i, 0, 1);
        }
        break;
    }
    p = gMembers;
    p += index;
    if (mode != 0) {
        for (i = 0; i < 6; i++) {
            p = MemberRecalcStats(p, i, 0, 0, 1);
        }
    }
}

/* puts an item in a slot (-1: by its type) and, with mode 0 or 3, adds up what the six
 * worn items give; mode 1 takes it from and returns the old one to the bag, mode 2
 * only changes the slot */
SaveMember *MemberEquip(SaveMember *m, s8 slot, s16 item, s8 mode) {
    ItemRecord *it = gItemTable;
    SaveStatus *pack = gSaveData;
    ItemEquipData *gear;
    s32 old;
    s32 id;
    s32 i;

    it += item;
    if (item != 0) {
        if (mode == 1 && pack->itemCount[item] == 0) {
            return m;
        }
        if (it->equip == ITEM_NONE) {
            return m;
        }
        if (slot == -1) {
            slot = it->type - 4;
        }
    }
    if (mode != 3) {
        switch (slot) {
            case 0:
                old = m->equip[0];
                break;
            case 1:
                old = m->equip[1];
                break;
            case 2:
                old = m->equip[2];
                break;
            case 3:
                old = m->equip[3];
                break;
            case 4:
                old = m->equip[4];
                break;
            case 5:
                old = m->equip[5];
                break;
        }
        switch (slot) {
            case 0:
                m->equip[0] = item;
                break;
            case 1:
                m->equip[1] = item;
                break;
            case 2:
                m->equip[2] = item;
                break;
            case 3:
                m->equip[3] = item;
                break;
            case 4:
                m->equip[4] = item;
                break;
            case 5:
                m->equip[5] = item;
                break;
        }
        if (mode != 0) {
            if (mode != 1) {
                return m;
            }
            if (item != 0) {
                pack->itemCount[item]--;
                if (pack->itemCount[old] < 0) {
                    pack->itemCount[old] = 0;
                }
            }
            if (old != 0) {
                pack->itemCount[old]++;
                if (pack->itemCount[old] >= 100) {
                    pack->itemCount[old] = 99;
                }
            }
            return m;
        }
    }
    m->ofe = m->str;
    m->def = m->sta;
    m->act = m->agi;
    m->mov = m->run;
    m->resistFire = 0;
    m->resistIce = 0;
    m->resistWind = 0;
    m->resistEarth = 0;
    m->resistThunder = 0;
    m->resistStatus = 0;
    for (i = 0; i < 6; i++) {
        switch (i) {
            case 0:
                id = m->equip[0];
                break;
            case 1:
                id = m->equip[1];
                break;
            case 2:
                id = m->equip[2];
                break;
            case 3:
                id = m->equip[3];
                break;
            case 4:
                id = m->equip[4];
                break;
            case 5:
                id = m->equip[5];
                break;
        }
        if (id != 0) {
            it = gItemTable;
            it += id;
            gear = (ItemEquipData *) ((u8 *) gItemTable + it->equip);
            m->ofe += gear->attack;
            m->def += gear->defence;
            m->act += gear->action;
            m->mov += gear->move;
            if (i != 0) {
                m->resistFire += gear->resistFire;
                m->resistIce += gear->resistIce;
                m->resistWind += gear->resistWind;
                m->resistEarth += gear->resistEarth;
                m->resistThunder += gear->resistThunder;
                m->resistStatus |= gear->status;
            }
        }
    }
    if (m->ofe >= 1000) {
        m->ofe = 999;
    }
    if (m->def >= 1000) {
        m->def = 999;
    }
    if (m->act >= 1000) {
        m->act = 999;
    }
    if (m->mov >= 1000) {
        m->mov = 999;
    }
    if (m->resistFire > 10) {
        m->resistFire = 10;
    }
    if (m->resistFire < -10) {
        m->resistFire = -10;
    }
    if (m->resistIce > 10) {
        m->resistIce = 10;
    }
    if (m->resistIce < -10) {
        m->resistIce = -10;
    }
    if (m->resistWind > 10) {
        m->resistWind = 10;
    }
    if (m->resistWind < -10) {
        m->resistWind = -10;
    }
    if (m->resistEarth > 10) {
        m->resistEarth = 10;
    }
    if (m->resistEarth < -10) {
        m->resistEarth = -10;
    }
    if (m->resistThunder > 10) {
        m->resistThunder = 10;
    }
    if (m->resistThunder < -10) {
        m->resistThunder = -10;
    }
    return m;
}

/* adds how much the set skills a member wears strengthen each kind of skill, kept to 0..9 */
void MemberAddSetSkillBonus(SaveMember *who, SkillBonus *stats) {
    ItemRecord *item = gItemTable;
    BookSkillSet *row = gSetSkillBookTable;
    SetSkillEffect *skill = gSetSkillTable;
    ItemEquipData *data;
    s32 id;
    s32 i;
    s32 j;
    f32 rate;

    for (i = 0; i < who->skillMax; i++) {
        id = who->skillItem[i];
        if (id == 0) {
            continue;
        }
        item = gItemTable;
        item += id;
        data = (ItemEquipData *) ((u8 *) gItemTable + item->equip);
        row = gSetSkillBookTable;
        row += data->effect;
        skill = gSetSkillTable;
        skill += row->skill[who->skillNo[i]].skill;
        rate = 100.0f;
        for (j = 0; j < row->skill[who->skillNo[i]].rank - 1; j++) {
            rate += skill->rankPercent;
        }
        rate /= 100.0f;
        stats->v[0] += skill->boost[0] * rate;
        if (stats->v[0] < 0) {
            stats->v[0] = 0;
        }
        if (stats->v[0] >= 10) {
            stats->v[0] = 9;
        }
        stats->v[1] += skill->boost[1] * rate;
        if (stats->v[1] < 0) {
            stats->v[1] = 0;
        }
        if (stats->v[1] >= 10) {
            stats->v[1] = 9;
        }
        stats->v[2] += skill->boost[2] * rate;
        if (stats->v[2] < 0) {
            stats->v[2] = 0;
        }
        if (stats->v[2] >= 10) {
            stats->v[2] = 9;
        }
        stats->v[3] += skill->boost[3] * rate;
        if (stats->v[3] < 0) {
            stats->v[3] = 0;
        }
        if (stats->v[3] >= 10) {
            stats->v[3] = 9;
        }
        stats->v[4] += skill->boost[4] * rate;
        if (stats->v[4] < 0) {
            stats->v[4] = 0;
        }
        if (stats->v[4] >= 10) {
            stats->v[4] = 9;
        }
        stats->v[5] += skill->boost[5] * rate;
        if (stats->v[5] < 0) {
            stats->v[5] = 0;
        }
        if (stats->v[5] >= 10) {
            stats->v[5] = 9;
        }
        stats->v[6] += skill->boost[6] * rate;
        if (stats->v[6] < 0) {
            stats->v[6] = 0;
        }
        if (stats->v[6] >= 10) {
            stats->v[6] = 9;
        }
        stats->v[7] += skill->boost[7] * rate;
        if (stats->v[7] < 0) {
            stats->v[7] = 0;
        }
        if (stats->v[7] >= 10) {
            stats->v[7] = 9;
        }
    }
}

/* puts book item at skill level into a member's slot and adds what the books they wear do to their figures; mode 0 checks the book, 1 only lowers hp, mp and sp to the new maxima, 3 leaves the slots alone */
SaveMember *MemberRecalcStats(SaveMember *m, s16 slot, s16 item, s16 level, s8 mode) {
    ItemRecord *it = gItemTable;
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
        equip = (ItemEquipData *)((u8 *) gItemTable + it->equip);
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
            it = gItemTable;
            table = gSetSkillBookTable;
            e = gSetSkillTable;
            it += m->skillItem[i];
            equip = (ItemEquipData *)((u8 *) gItemTable + it->equip);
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
