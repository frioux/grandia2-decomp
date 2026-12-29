/* Using items and skills from the menu, what their effects do to members, and
 * applying what the menu changed. */
#include "common.h"
#include "slots.h"
#include "field_item.h"
#include "field_member.h"
#include "field_menu.h"
#include "field_save.h"
#include "field_skill.h"

/* what using an item or a skill does; the first fields are ItemUseData's */
typedef struct {
    s8 type;   /* 1 to 3 give back hp, mp, sp; 15 does what `effect` says */
    s8 target; /* 1 one member, 3 the party */
    s16 power;
    s16 base;
    s8 status; /* the ailments it cures */
    u8 effect;
    s16 spread;
} MenuAction;

/* the figures an action adds to one member */
typedef struct {
    s16 maxHp;
    s16 hp;
    s16 maxMp;
    s16 mp;
    s16 maxSp;
    s16 sp;
    s16 stat[6];
    u16 pad18[4];
    u8 cures;
    u8 pad21;
} ActionGain;

extern ItemRecord *gItemTable;
extern SkillRecord *gSkillTable;
extern SaveMember *MemberRecalcStats(SaveMember *m, s16 slot, s16 item, s16 level, s8 mode);
extern s32 gMenuMemberCount;
extern s32 gMenuMembers[];
extern u16 gMenuPage;
extern f32 WornItemCostRate(s32 member, s32 magic);
extern void MemberAddSetSkillBonus(SaveMember *member, SkillBonus *bonus);

void ItemEffectAddToMember(s32 index, ActionGain *d);

/* works out what an item or skill does and gives it to whom it is used on */
void ItemEffectApply(MenuAction *e, s32 who) {
    ActionGain gain;
    MemberSkill *set;
    SkillRecord *list;
    s32 i;
    s32 j;
    set = gMemberSkillTable[0].skill;
    (*((s32 (**)()) memsetSlot))(&gain, 0, sizeof(ActionGain));
    if (e->base != 0) {
        e->power = (e->power * ((e->base + e->spread) * 0.01f)) * (((((f32) syRand()) * 0.000030517578125f) * 0.2f) + 0.9f);
    }
    gain.cures = e->status;
    if (e->type == 1) {
        gain.hp += e->power;
    } else
        if (e->type == 2) {
        gain.mp += e->power;
    } else
        if (e->type == 3) {
        gain.sp += e->power;
    } else
        if (e->type == 0xF) {
        switch (e->effect) {
            case 0x3D:
                gMenuPartyChanges->skillPoints += e->power;
                gMenuPartyChanges->flags |= 0x80;
                break;
            case 0x3E:
                gMenuPartyChanges->magicPoints += e->power;
                gMenuPartyChanges->flags |= 0x80;
                break;
            case 0x3F:
                gain.maxHp += e->power;
                gain.hp += e->power;
                break;
            case 0x40:
                gain.maxMp += e->power;
                gain.mp += e->power;
                break;
            case 0x41:
                gain.maxSp += e->power;
                gain.sp += e->power;
                break;
            case 0x42:
                gain.stat[0] += e->power;
                break;
            case 0x43:
                gain.stat[1] += e->power;
                break;
            case 0x44:
                gain.stat[2] += e->power;
                break;
            case 0x45:
                gain.stat[3] += e->power;
                break;
            case 0x46:
                gain.stat[4] += e->power;
                break;
            case 0x47:
                gain.stat[5] += e->power;
                break;
            case 0x48:
                gain.maxHp += e->power;
                gain.hp += e->power;
                gain.maxMp += e->power;
                gain.mp += e->power;
                gain.maxSp += e->power;
                gain.sp += e->power;
                break;
            case 0x49:
                gain.stat[0] += e->power;
                gain.stat[1] += e->power;
                gain.stat[2] += e->power;
                gain.stat[3] += e->power;
                gain.stat[4] += e->power;
                gain.stat[5] += e->power;
                break;
            case 0x4A:
                set += 36;
                gMenuPartyChanges->skillPoints = 0;
                for (i = 0; i < 4; i++) {
                    MemberSkill *pair = &set[i];

                    list = gSkillTable;
                    list += pair->skill;
                    for (j = 0; j < pair->rank; j++) {
                        gMenuPartyChanges->skillPoints += list->price[j];
                    }
                }
                gMenuPartyChanges->flags |= 0x80;
                break;
        }
    }
    switch (e->target) {
        case 1:
            ItemEffectAddToMember(who, &gain);
            if (who == 3) {
            ItemEffectAddToMember(6, &gain);
        }
            break;
        case 3:
            for (i = 0; i < gMenuMemberCount; i++) {
            ItemEffectAddToMember(gMenuMembers[i], &gain);
            if (gMenuMembers[i] == 3) {
                ItemEffectAddToMember(6, &gain);
            }
        }
            break;
    }
}

/* the largest power of ten not above x (1 for less than 10) */
s32 Pow10Floor(s32 x) {
    s32 v;

    for (v = 10;; v *= 10) {
        if (x < v) {
            return v / 10;
        }
    }
}

/* moves what is pending into the totals and the members' figures: all of it at
 * once, or a digit's worth a frame */
void MenuApplyPartyChanges(s32 all) {
    SaveMember copy;
    s32 list[8];
    SaveStatus *party = gSaveData;
    s32 count;
    s32 i;
    s32 who;
    s32 n;
    SaveMember *m = gMembers;
    MemberGain *g;
    if ((gMenuPartyChanges == 0) || ((gMenuPage & 0xF000) == 0xE000)) {
        return;
    }
    if (all) {
        for (i = 0; i < gMenuMemberCount; i++) {
            who = gMenuMembers[i];
            g = &gMenuPartyChanges->gain[who];
            g->shown = 0;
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
        if (gMenuPartyChanges->skillPoints != 0) {
            party->skillPoints += gMenuPartyChanges->skillPoints;
            gMenuPartyChanges->skillPoints = 0;
        }
        if (gMenuPartyChanges->magicPoints != 0) {
            party->magicPoints += gMenuPartyChanges->magicPoints;
            gMenuPartyChanges->magicPoints = 0;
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
        if (gMenuPartyChanges->skillPoints != 0) {
            n = Pow10Floor((s32) __builtin_fabsf(gMenuPartyChanges->skillPoints));
            party->skillPoints += n;
            gMenuPartyChanges->skillPoints -= n;
        }
        if (gMenuPartyChanges->magicPoints != 0) {
            n = Pow10Floor((s32) __builtin_fabsf(gMenuPartyChanges->magicPoints));
            party->magicPoints += n;
            gMenuPartyChanges->magicPoints -= n;
        }
    }
    if (party->gold > 9999999) {
        party->gold = 9999999;
        gMenuPartyChanges->gold = 0;
    }
    if (party->skillPoints > 99999) {
        party->skillPoints = 99999;
        gMenuPartyChanges->skillPoints = 0;
    }
    if (party->magicPoints > 99999) {
        party->magicPoints = 99999;
        gMenuPartyChanges->magicPoints = 0;
    }
    if (((gMenuPartyChanges->gold != 0) || (gMenuPartyChanges->skillPoints != 0)) || (gMenuPartyChanges->magicPoints != 0)) {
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
                m->str += g->stat[0];
                g->stat[0] = 0;
            }
            if (g->stat[1] != 0) {
                m->sta += g->stat[1];
                g->stat[1] = 0;
            }
            if (g->stat[2] != 0) {
                m->agi += g->stat[2];
                g->stat[2] = 0;
            }
            if (g->stat[3] != 0) {
                m->run += g->stat[3];
                g->stat[3] = 0;
            }
            if (g->stat[4] != 0) {
                m->mgp += g->stat[4];
                g->stat[4] = 0;
            }
            if (g->stat[5] != 0) {
                m->mrg += g->stat[5];
                g->stat[5] = 0;
            }
            if (g->maxHp != 0) {
                m->maxHp += g->maxHp;
                g->maxHp = 0;
            }
            if (g->maxMp != 0) {
                m->maxMp += g->maxMp;
                g->maxMp = 0;
            }
            if (g->maxSp != 0) {
                m->maxSp += g->maxSp;
                g->maxSp = 0;
            }
            if (!(m->status & 0x80)) {
                if (g->hp != 0) {
                    m->hp += g->hp;
                    g->hp = 0;
                }
                if (g->mp != 0) {
                    m->mp += g->mp;
                    g->mp = 0;
                }
                if (g->sp != 0) {
                    m->sp += g->sp;
                    g->sp = 0;
                }
            }
            gMenuPartyChanges->flags &= ~(1 << who);
        } else {
            if (g->stat[0] != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->stat[0]));
                m->str += n;
                g->stat[0] -= n;
            }
            if (g->stat[1] != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->stat[1]));
                m->sta += n;
                g->stat[1] -= n;
            }
            if (g->stat[2] != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->stat[2]));
                m->agi += n;
                g->stat[2] -= n;
            }
            if (g->stat[3] != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->stat[3]));
                m->run += n;
                g->stat[3] -= n;
            }
            if (g->stat[4] != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->stat[4]));
                m->mgp += n;
                g->stat[4] -= n;
            }
            if (g->stat[5] != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->stat[5]));
                m->mrg += n;
                g->stat[5] -= n;
            }
            if (g->maxHp != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->maxHp));
                m->maxHp += n;
                g->maxHp -= n;
            }
            if (g->maxMp != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->maxMp));
                m->maxMp += n;
                g->maxMp -= n;
            }
            if (g->maxSp != 0) {
                n = Pow10Floor((s32) __builtin_fabsf(g->maxSp));
                m->maxSp += n;
                g->maxSp -= n;
            }
            if (!(m->status & 0x80)) {
                if (g->hp != 0) {
                    n = Pow10Floor((s32) __builtin_fabsf(g->hp));
                    m->hp += n;
                    g->hp -= n;
                }
                if (g->mp != 0) {
                    n = Pow10Floor((s32) __builtin_fabsf(g->mp));
                    m->mp += n;
                    g->mp -= n;
                }
                if (g->sp != 0) {
                    n = Pow10Floor((s32) __builtin_fabsf(g->sp));
                    m->sp += n;
                    g->sp -= n;
                }
            }
        }
        if (m->str > 999) {
            m->str = 999;
            g->stat[0] = 0;
        }
        if (m->sta > 999) {
            m->sta = 999;
            g->stat[1] = 0;
        }
        if (m->agi > 999) {
            m->agi = 999;
            g->stat[2] = 0;
        }
        if (m->run > 999) {
            m->run = 999;
            g->stat[3] = 0;
        }
        if (m->mgp > 999) {
            m->mgp = 999;
            g->stat[4] = 0;
        }
        if (m->mrg > 999) {
            m->mrg = 999;
            g->stat[5] = 0;
        }
        if (m->maxHp > 9999) {
            m->maxHp = 9999;
            g->maxHp = 0;
        }
        if (m->maxMp > 999) {
            m->maxMp = 999;
            g->maxMp = 0;
        }
        if (m->maxSp > 999) {
            m->maxSp = 999;
            g->maxSp = 0;
        }
        if (m->hp > 9999) {
            m->hp = 9999;
            g->hp = 0;
        }
        if (m->mp > 999) {
            m->mp = 999;
            g->mp = 0;
        }
        if (m->sp > 999) {
            m->sp = 999;
            g->sp = 0;
        }
        memcpy(&copy, m, sizeof(SaveMember));
        MemberRecalcStats(&copy, 0, 0, 0, 3);
        if (m->hp > copy.maxHp) {
            m->hp = copy.maxHp;
            g->hp = 0;
        }
        if (m->mp > copy.maxMp) {
            m->mp = copy.maxMp;
            g->mp = 0;
        }
        if (m->sp > copy.maxSp) {
            m->sp = copy.maxSp;
            g->sp = 0;
        }
        if ((((((((((((g->stat[0] != 0) || (g->stat[1] != 0)) || (g->stat[2] != 0)) || (g->stat[3] != 0)) || (g->stat[4] != 0)) || (g->stat[5] != 0)) || (g->maxHp != 0)) || (g->maxMp != 0)) || (g->maxSp != 0)) || (g->hp != 0)) || (g->mp != 0)) || (g->sp != 0)) {
            gMenuPartyChanges->flags |= 1 << who;
        } else {
            gMenuPartyChanges->flags &= ~(1 << who);
        }
    }
}

/* works out a party member's stats with a list of changes, keeping them for the menu */
void ItemEffectAddToMember(s32 index, ActionGain *d) {
    SaveMember copy;
    SaveMember *member = gMembers;
    MemberGain *stats;

    member += index;
    stats = &gMenuPartyChanges->gain[index];
    (*((s32(**)(SaveMember *, SaveMember *, s32))memcpySlot))(&copy, member, sizeof(SaveMember));
    MemberRecalcStats(&copy, 0, 0, 0, 3);
    gMenuPartyChanges->flags |= 1 << index;
    stats->maxHp = d->maxHp;
    stats->maxMp = d->maxMp;
    stats->maxSp = d->maxSp;
    if (!(member->status & 0x80)) {
        stats->hp += d->hp;
        stats->mp += d->mp;
        stats->sp += d->sp;
    } else if (d->cures & 0x80) {
        stats->hp = copy.maxHp;
    }
    stats->stat[0] = d->stat[0];
    stats->stat[1] = d->stat[1];
    stats->stat[2] = d->stat[2];
    stats->stat[3] = d->stat[3];
    stats->stat[4] = d->stat[4];
    stats->stat[5] = d->stat[5];
    member->status &= ~d->cures;
}

/* whether using an item would change anything */
s32 ItemEffectCanApply(MenuAction *e, s32 who) {
    s32 targets[4];
    SaveMember now;
    SaveStatus *pack = gSaveData;
    SaveMember *member = gMembers;
    MemberGain *gain;
    s32 count;
    s32 i;

    if (e->target == 1) {
        targets[0] = who;
        count = 1;
    } else if (e->target == 3) {
        count = gMenuMemberCount;
        for (i = 0; i < count; i++) {
            targets[i] = gMenuMembers[i];
        }
    } else if (e->type == 0xF) {
        switch (e->effect) {
            case 0x3D:
                if (pack->skillPoints + gMenuPartyChanges->skillPoints > 99998) {
                    break;
                }
                return 1;
            case 0x3E:
                if (pack->magicPoints + gMenuPartyChanges->magicPoints > 99998) {
                    break;
                }
                return 1;
            case 0x4A:
                if (pack->skillPoints + gMenuPartyChanges->skillPoints > 99998) {
                    break;
                }
                return 1;
        }
        return 0;
    } else {
        return 0;
    }
    for (i = 0; i < count; i++) {
        member = gMembers;
        member += targets[i];
        gain = &gMenuPartyChanges->gain[targets[i]];
        (*(s32 (**)(SaveMember *, SaveMember *, s32))memcpySlot)(&now, member, sizeof(SaveMember));
        MemberRecalcStats(&now, 0, 0, 0, 3);
        if (member->status & e->status) {
            return 1;
        }
        if (e->type == 1 && now.hp + gain->hp < now.maxHp) {
            return 1;
        }
        if (e->type == 2 && now.mp + gain->mp < now.maxMp) {
            return 1;
        }
        if (e->type == 3 && now.sp + gain->sp < now.maxSp) {
            return 1;
        }
        if (e->type == 0xF) {
            switch (e->effect) {
                case 0x3F:
                    if (now.maxHp + gain->maxHp < 9999) {
                        return 1;
                    }
                    break;
                case 0x40:
                    if (now.maxMp + gain->maxMp < 999) {
                        return 1;
                    }
                    break;
                case 0x41:
                    if (now.maxSp + gain->maxSp < 999) {
                        return 1;
                    }
                    break;
                case 0x42:
                    if (now.str + gain->stat[0] < 999) {
                        return 1;
                    }
                    break;
                case 0x43:
                    if (now.sta + gain->stat[1] < 999) {
                        return 1;
                    }
                    break;
                case 0x44:
                    if (now.agi + gain->stat[2] < 999) {
                        return 1;
                    }
                    break;
                case 0x45:
                    if (now.run + gain->stat[3] < 999) {
                        return 1;
                    }
                    break;
                case 0x46:
                    if (now.mgp + gain->stat[4] < 999) {
                        return 1;
                    }
                    break;
                case 0x47:
                    if (now.mrg + gain->stat[5] < 999) {
                        return 1;
                    }
                    break;
                case 0x48:
                    if (now.maxHp + gain->maxHp < 9999
                        || now.maxMp + gain->maxMp < 999
                        || now.maxSp + gain->maxSp < 999) {
                        return 1;
                    }
                    break;
                case 0x49:
                    if (now.str + gain->stat[0] < 999
                        || now.sta + gain->stat[1] < 999
                        || now.agi + gain->stat[2] < 999
                        || now.run + gain->stat[3] < 999
                        || now.mgp + gain->stat[4] < 999
                        || now.mrg + gain->stat[5] < 999) {
                        return 1;
                    }
                    break;
            }
        }
    }
    return 0;
}

/* uses one of an item on a member; -1 if it would do nothing, else how many are
 * left (1 where the item is not used up) */
s32 ItemUse(s16 id, s32 member) {
    MenuAction use;
    SaveStatus *pack = gSaveData;
    ItemRecord *item = &gItemTable[id];
    SaveMember *m = gMembers;
    ItemUseData *effect;
    s32 rate;
    m += member;
    if ((pack->itemCount[id] != 0) && (item->use != 0xFFFFFFFF)) {
        effect = (ItemUseData *) (((u8 *) gItemTable) + item->use);
        if ((effect->target == 1) && (m->status & 0x80)) {
            if (!(effect->status & 0x80)) {
                return -1;
            }
        }
        use.type = effect->type;
        use.target = effect->target;
        use.power = effect->power;
        use.base = 0;
        use.status = effect->status;
        use.effect = effect->useEffect;
        use.spread = 0;
        if (ItemEffectCanApply(&use, member) != 0) {
            goto done;
        }
    }
    return -1;
done:
    ItemEffectApply(&use, member);
    rate = effect->destroy;
    if (rate == 0) {
        return 1;
    }
    if (rate != 100) {
        if (rate > syRand() * 0.000030517578f * 100.0f) {
            return 1;
        }
    }
    return --pack->itemCount[id];
}

/* uses a skill of a member's book, on `target` or, with -1, only to see whether
 * the member can pay for it */
s32 MemberUseSkill(s16 who, s16 book, s16 slot, s32 target) {
    MenuAction use;
    SkillBonus stats;
    SkillBook *set = gSkillBookTable;
    SaveMember *member = gMembers;
    SaveMember *other = gMembers;
    SkillRecord *skill = gSkillTable;
    s16 cost;
    SkillBookSlot *entry;

    set += book;
    member += who;
    other += target;
    entry = &set->skill[slot];
    skill += entry->skill;
    if (entry->rank == 0) {
        return -1;
    }
    if (slot < 0x3D) {
        if ((gMenuPage & 0xF000) != 0x4000) {
            cost = (s32) floorf((skill->cost * WornItemCostRate(who, 0)) + 0.001f);
        } else {
            cost = skill->cost;
        }
        if (member->mp < cost) {
            return -1;
        }
        if (target != -1) {
            use.type = skill->pointKind;
            use.target = skill->kind;
            use.power = member->mrg + skill->power;
            use.base = skill->base;
            use.status = skill->status;
            use.effect = skill->effect;
            (*(s32 (**)(SkillBonus *, s32, s32))memsetSlot)(&stats, 0, sizeof(SkillBonus));
            MemberAddSetSkillBonus(member, &stats);
            if (set->skill[slot].skill < 5) {
                use.spread = skill->spread * stats.v[0];
            } else if (set->skill[slot].skill < 10) {
                use.spread = skill->spread * stats.v[1];
            } else if (set->skill[slot].skill < 16) {
                use.spread = skill->spread * stats.v[5];
            } else if (set->skill[slot].skill < 21) {
                use.spread = skill->spread * stats.v[2];
            } else if (set->skill[slot].skill < 25) {
                use.spread = skill->spread * stats.v[6];
            } else if (set->skill[slot].skill < 30) {
                use.spread = skill->spread * stats.v[3];
            } else if (set->skill[slot].skill < 36) {
                use.spread = skill->spread * stats.v[7];
            } else {
                use.spread = skill->spread * stats.v[4];
            }
            if ((s8) use.target == 1 && (other->status & 0x80)) {
                if (!(use.status & 0x80)) {
                    return -1;
                }
            }
            if (ItemEffectCanApply(&use, target) == 0) {
                return -1;
            }
            member->mp -= cost;
            ItemEffectApply(&use, target);
            return 0;
        }
    } else {
        if ((gMenuPage & 0xF000) != 0x4000) {
            cost = (s32) floorf((skill->cost * WornItemCostRate(who, 1)) + 0.001f);
        } else {
            cost = skill->cost;
        }
        if (member->sp < cost) {
            return -1;
        }
        if (target != -1) {
            member->sp -= cost;
        }
    }
    return 0;
}

/* whether a character can wear an item */
s32 ItemCanMemberUse(s32 member, s32 item) {
    u8 *file = (u8 *) gItemTable;
    s32 at = item * 0x50;
    u32 equip = *(u32 *) (file + at + 0x44);

    if (equip == ITEM_NONE) {
        return 0;
    }
    return (((ItemEquipData *) (file + equip))->users >> member) & 1;
}
