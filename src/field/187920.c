#include "common.h"
#include "field_member.h"
#include "field_debug.h"

extern s32 gDebugMemberCursor[];

/* 10 to the power of n: the step for the digit under the cursor. */
static inline s32 Pow10(s32 n) {
    s32 p = 1;

    for (; n != 0; n--) {
        p *= 10;
    }
    return p;
}

/* moves the status page's cursor, steps the chosen value and keeps every one in range */
void DebugMemberStatsInput(void) {
    s8 widths[23] = STR_0023E4F0;
    SaveMember *members = gMembers;
    SaveMember *member;
    s32 place;
    s32 digit;
    s32 i;
    s32 temp_new;
    member = members;
    if (gFieldPad->pressed & PAD_A) {
        gDebugMemberCursor[0]++;
    }
    if (gFieldPad->pressed & PAD_X) {
        gDebugMemberCursor[0]--;
    }
    if (gDebugMemberCursor[0] < 0) {
        gDebugMemberCursor[0] = 0;
    }
    if (((u32) gDebugMemberCursor[0]) >= 0x17) {
        gDebugMemberCursor[0] = 0x16;
    }
    if (gFieldPad->pressed & PAD_RIGHT) {
        gDebugMemberCursor[1]++;
    }
    if (gFieldPad->pressed & PAD_LEFT) {
        gDebugMemberCursor[1]--;
    }
    if (gDebugMemberCursor[1] < 0) {
        gDebugMemberCursor[1] = 0;
    }
    if (gDebugMemberCursor[1] >= widths[gDebugMemberCursor[0]]) {
        gDebugMemberCursor[1] = widths[gDebugMemberCursor[0]] - 1;
    }
    if (gFieldPad->pressed & PAD_TRIGGER_L) {
        gDebugMemberCursor[2]--;
    }
    if (gFieldPad->pressed & PAD_TRIGGER_R) {
        gDebugMemberCursor[2]++;
    }
    if (gDebugMemberCursor[2] < 0) {
        gDebugMemberCursor[2] = 0xC;
    }
    if (gDebugMemberCursor[2] >= 0xD) {
        gDebugMemberCursor[2] = 0;
    }
    temp_new = gDebugMemberCursor[1] + 1;
    digit = widths[gDebugMemberCursor[0]] - temp_new;
    place = Pow10(digit);
    member += gDebugMemberCursor[2];
    if (gFieldPad->pressed & PAD_DOWN) {
        switch (gDebugMemberCursor[0]) {
            case 0:
                member->level -= place;
                break;
            case 1:
                member->exp -= place;
                break;
            case 2:
                member->nextExp -= place;
                break;
            case 3:
                member->status &= ~(1 << digit);
                break;
            case 4:
                member->maxHp -= place;
                break;
            case 5:
                member->hp -= place;
                break;
            case 6:
                member->maxMp -= place;
                break;
            case 7:
                member->mp -= place;
                break;
            case 8:
                member->maxSp -= place;
                break;
            case 9:
                member->sp -= place;
                break;
            case 10:
                member->str -= place;
                break;
            case 11:
                member->sta -= place;
                break;
            case 12:
                member->agi -= place;
                break;
            case 13:
                member->run -= place;
                break;
            case 14:
                member->mgp -= place;
                break;
            case 15:
                member->mrg -= place;
                break;
            case 16:
                member->skillMax -= place;
                break;
            case 17:
                member->resistFire -= place;
                break;
            case 18:
                member->resistIce -= place;
                break;
            case 19:
                member->resistWind -= place;
                break;
            case 20:
                member->resistEarth -= place;
                break;
            case 21:
                member->resistThunder -= place;
                break;
            case 22:
                member->resistStatus &= ~(1 << digit);
                break;
        }
    }
    if (gFieldPad->pressed & PAD_UP) {
        switch (gDebugMemberCursor[0]) {
            case 0:
                member->level += place;
                break;
            case 1:
                member->exp += place;
                break;
            case 2:
                member->nextExp += place;
                break;
            case 3:
                member->status |= 1 << digit;
                break;
            case 4:
                member->maxHp += place;
                break;
            case 5:
                member->hp += place;
                break;
            case 6:
                member->maxMp += place;
                break;
            case 7:
                member->mp += place;
                break;
            case 8:
                member->maxSp += place;
                break;
            case 9:
                member->sp += place;
                break;
            case 10:
                member->str += place;
                break;
            case 11:
                member->sta += place;
                break;
            case 12:
                member->agi += place;
                break;
            case 13:
                member->run += place;
                break;
            case 14:
                member->mgp += place;
                break;
            case 15:
                member->mrg += place;
                break;
            case 16:
                member->skillMax += place;
                break;
            case 17:
                member->resistFire += place;
                break;
            case 18:
                member->resistIce += place;
                break;
            case 19:
                member->resistWind += place;
                break;
            case 20:
                member->resistEarth += place;
                break;
            case 21:
                member->resistThunder += place;
                break;
            case 22:
                member->resistStatus |= 1 << digit;
                break;
        }
    }
    if (member->level < 0) {
        member->level = 0;
    }
    if (member->level >= 100) {
        member->level = 99;
    }
    if (member->exp < 0) {
        member->exp = 0;
    }
    if (member->exp > 9999999) {
        member->exp = 9999999;
    }
    if (member->nextExp < 0) {
        member->nextExp = 0;
    }
    if (member->nextExp > 9999999) {
        member->nextExp = 9999999;
    }
    if (member->maxHp < 0) {
        member->maxHp = 0;
    }
    if (member->maxHp >= 10000) {
        member->maxHp = 9999;
    }
    if (member->hp < 0) {
        member->hp = 0;
    }
    if (member->hp >= 10000) {
        member->hp = 9999;
    }
    if (member->maxMp < 0) {
        member->maxMp = 0;
    }
    if (member->maxMp >= 1000) {
        member->maxMp = 999;
    }
    if (member->mp < 0) {
        member->mp = 0;
    }
    if (member->mp >= 1000) {
        member->mp = 999;
    }
    if (member->maxSp < 0) {
        member->maxSp = 0;
    }
    if (member->maxSp >= 1000) {
        member->maxSp = 999;
    }
    if (member->sp < 0) {
        member->sp = 0;
    }
    if (member->sp >= 1000) {
        member->sp = 999;
    }
    if (member->str < 0) {
        member->str = 0;
    }
    if (member->str >= 1000) {
        member->str = 999;
    }
    if (member->sta < 0) {
        member->sta = 0;
    }
    if (member->sta >= 1000) {
        member->sta = 999;
    }
    if (member->agi < 0) {
        member->agi = 0;
    }
    if (member->agi >= 1000) {
        member->agi = 999;
    }
    if (member->run < 0) {
        member->run = 0;
    }
    if (member->run >= 1000) {
        member->run = 999;
    }
    if (member->mgp < 0) {
        member->mgp = 0;
    }
    if (member->mgp >= 1000) {
        member->mgp = 999;
    }
    if (member->mrg < 0) {
        member->mrg = 0;
    }
    if (member->mrg >= 1000) {
        member->mrg = 999;
    }
    if (member->ofe < 0) {
        member->ofe = 0;
    }
    if (member->ofe >= 1000) {
        member->ofe = 999;
    }
    if (member->def < 0) {
        member->def = 0;
    }
    if (member->def >= 1000) {
        member->def = 999;
    }
    if (member->act < 0) {
        member->act = 0;
    }
    if (member->act >= 1000) {
        member->act = 999;
    }
    if (member->mov < 0) {
        member->mov = 0;
    }
    if (member->mov >= 1000) {
        member->mov = 999;
    }
    if (member->equip[0] < 0) {
        member->equip[0] = 0;
    }
    if (member->equip[0] >= 800) {
        member->equip[0] = 799;
    }
    if (member->equip[1] < 0) {
        member->equip[1] = 0;
    }
    if (member->equip[1] >= 800) {
        member->equip[1] = 799;
    }
    if (member->equip[2] < 0) {
        member->equip[2] = 0;
    }
    if (member->equip[2] >= 800) {
        member->equip[2] = 799;
    }
    if (member->equip[3] < 0) {
        member->equip[3] = 0;
    }
    if (member->equip[3] >= 800) {
        member->equip[3] = 799;
    }
    if (member->equip[4] < 0) {
        member->equip[4] = 0;
    }
    if (member->equip[4] >= 800) {
        member->equip[4] = 799;
    }
    if (member->equip[5] < 0) {
        member->equip[5] = 0;
    }
    if (member->equip[5] >= 800) {
        member->equip[5] = 799;
    }
    if (member->skillMax < 0) {
        member->skillMax = 0;
    }
    if (member->skillMax >= 8) {
        member->skillMax = 7;
    }
    for (i = 0; i < 6; i++) {
        if (member->skillNo[i] < 0) {
            member->skillNo[i] = 0;
        }
        if (member->skillNo[i] >= 8) {
            member->skillNo[i] = 7;
        }
    }
    if (member->resistFire < (-10)) {
        member->resistFire = -10;
    }
    if (member->resistFire >= 11) {
        member->resistFire = 10;
    }
    if (member->resistIce < (-10)) {
        member->resistIce = -10;
    }
    if (member->resistIce >= 11) {
        member->resistIce = 10;
    }
    if (member->resistWind < (-10)) {
        member->resistWind = -10;
    }
    if (member->resistWind >= 11) {
        member->resistWind = 10;
    }
    if (member->resistEarth < (-10)) {
        member->resistEarth = -10;
    }
    if (member->resistEarth >= 11) {
        member->resistEarth = 10;
    }
    if (member->resistThunder < (-10)) {
        member->resistThunder = -10;
    }
    if (member->resistThunder >= 11) {
        member->resistThunder = 10;
    }
    if (member->ai < 0) {
        member->ai = 0;
    }
    if (member->ai >= 8) {
        member->ai = 7;
    }
}
