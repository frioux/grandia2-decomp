#include "common.h"
#include "field_debug.h"

typedef struct {
    /* 0x00 */ u8 unk0[0x12];
    /* 0x12 */ s8 level;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ s32 exp;
    /* 0x18 */ s32 total;
    /* 0x1C */ s16 stats[2];
    /* 0x20 */ s16 values[10];
    /* 0x34 */ s16 growth[4];
    /* 0x3C */ u8 unk3C[4];
    /* 0x40 */ s16 caps[6];
    /* 0x4C */ s8 rank;
    /* 0x4D */ u8 unk4D[6];
    /* 0x53 */ s8 skills[6];
    /* 0x59 */ s8 bonus[5];
    /* 0x5E */ u8 flagsB;
    /* 0x5F */ u8 unk5F[8];
    /* 0x67 */ u8 flagsA;
    /* 0x68 */ s8 extra;
    /* 0x69 */ u8 unk69[3];
} DebugMember; /* 0x6C */

extern DebugMember *gMembers;
extern s32 gDebugMemberCursor[];

/* 10 to the power of n: the step for the digit under the cursor. */
static inline s32 Pow10(s32 n) {
    s32 p = 1;

    for (; n != 0; n--) {
        p *= 10;
    }
    return p;
}

void DebugMemberStatsInput(void) {
    s8 widths[23] = STR_0023E4F0;
    DebugMember *members = gMembers;
    DebugMember *member;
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
                member->total -= place;
                break;
            case 3:
                member->flagsA &= ~(1 << digit);
                break;
            case 4:
                member->stats[0] -= place;
                break;
            case 5:
                member->stats[1] -= place;
                break;
            case 6:
                member->values[0] -= place;
                break;
            case 7:
                member->values[1] -= place;
                break;
            case 8:
                member->values[2] -= place;
                break;
            case 9:
                member->values[3] -= place;
                break;
            case 10:
                member->values[4] -= place;
                break;
            case 11:
                member->values[5] -= place;
                break;
            case 12:
                member->values[6] -= place;
                break;
            case 13:
                member->values[7] -= place;
                break;
            case 14:
                member->values[8] -= place;
                break;
            case 15:
                member->values[9] -= place;
                break;
            case 16:
                member->rank -= place;
                break;
            case 17:
                member->bonus[0] -= place;
                break;
            case 18:
                member->bonus[4] -= place;
                break;
            case 19:
                member->bonus[1] -= place;
                break;
            case 20:
                member->bonus[2] -= place;
                break;
            case 21:
                member->bonus[3] -= place;
                break;
            case 22:
                member->flagsB &= ~(1 << digit);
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
                member->total += place;
                break;
            case 3:
                member->flagsA |= 1 << digit;
                break;
            case 4:
                member->stats[0] += place;
                break;
            case 5:
                member->stats[1] += place;
                break;
            case 6:
                member->values[0] += place;
                break;
            case 7:
                member->values[1] += place;
                break;
            case 8:
                member->values[2] += place;
                break;
            case 9:
                member->values[3] += place;
                break;
            case 10:
                member->values[4] += place;
                break;
            case 11:
                member->values[5] += place;
                break;
            case 12:
                member->values[6] += place;
                break;
            case 13:
                member->values[7] += place;
                break;
            case 14:
                member->values[8] += place;
                break;
            case 15:
                member->values[9] += place;
                break;
            case 16:
                member->rank += place;
                break;
            case 17:
                member->bonus[0] += place;
                break;
            case 18:
                member->bonus[4] += place;
                break;
            case 19:
                member->bonus[1] += place;
                break;
            case 20:
                member->bonus[2] += place;
                break;
            case 21:
                member->bonus[3] += place;
                break;
            case 22:
                member->flagsB |= 1 << digit;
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
    if (member->total < 0) {
        member->total = 0;
    }
    if (member->total > 9999999) {
        member->total = 9999999;
    }
    if (member->stats[0] < 0) {
        member->stats[0] = 0;
    }
    if (member->stats[0] >= 10000) {
        member->stats[0] = 9999;
    }
    if (member->stats[1] < 0) {
        member->stats[1] = 0;
    }
    if (member->stats[1] >= 10000) {
        member->stats[1] = 9999;
    }
    if (member->values[0] < 0) {
        member->values[0] = 0;
    }
    if (member->values[0] >= 1000) {
        member->values[0] = 999;
    }
    if (member->values[1] < 0) {
        member->values[1] = 0;
    }
    if (member->values[1] >= 1000) {
        member->values[1] = 999;
    }
    if (member->values[2] < 0) {
        member->values[2] = 0;
    }
    if (member->values[2] >= 1000) {
        member->values[2] = 999;
    }
    if (member->values[3] < 0) {
        member->values[3] = 0;
    }
    if (member->values[3] >= 1000) {
        member->values[3] = 999;
    }
    if (member->values[4] < 0) {
        member->values[4] = 0;
    }
    if (member->values[4] >= 1000) {
        member->values[4] = 999;
    }
    if (member->values[5] < 0) {
        member->values[5] = 0;
    }
    if (member->values[5] >= 1000) {
        member->values[5] = 999;
    }
    if (member->values[6] < 0) {
        member->values[6] = 0;
    }
    if (member->values[6] >= 1000) {
        member->values[6] = 999;
    }
    if (member->values[7] < 0) {
        member->values[7] = 0;
    }
    if (member->values[7] >= 1000) {
        member->values[7] = 999;
    }
    if (member->values[8] < 0) {
        member->values[8] = 0;
    }
    if (member->values[8] >= 1000) {
        member->values[8] = 999;
    }
    if (member->values[9] < 0) {
        member->values[9] = 0;
    }
    if (member->values[9] >= 1000) {
        member->values[9] = 999;
    }
    if (member->growth[0] < 0) {
        member->growth[0] = 0;
    }
    if (member->growth[0] >= 1000) {
        member->growth[0] = 999;
    }
    if (member->growth[1] < 0) {
        member->growth[1] = 0;
    }
    if (member->growth[1] >= 1000) {
        member->growth[1] = 999;
    }
    if (member->growth[2] < 0) {
        member->growth[2] = 0;
    }
    if (member->growth[2] >= 1000) {
        member->growth[2] = 999;
    }
    if (member->growth[3] < 0) {
        member->growth[3] = 0;
    }
    if (member->growth[3] >= 1000) {
        member->growth[3] = 999;
    }
    if (member->caps[0] < 0) {
        member->caps[0] = 0;
    }
    if (member->caps[0] >= 800) {
        member->caps[0] = 799;
    }
    if (member->caps[1] < 0) {
        member->caps[1] = 0;
    }
    if (member->caps[1] >= 800) {
        member->caps[1] = 799;
    }
    if (member->caps[2] < 0) {
        member->caps[2] = 0;
    }
    if (member->caps[2] >= 800) {
        member->caps[2] = 799;
    }
    if (member->caps[3] < 0) {
        member->caps[3] = 0;
    }
    if (member->caps[3] >= 800) {
        member->caps[3] = 799;
    }
    if (member->caps[4] < 0) {
        member->caps[4] = 0;
    }
    if (member->caps[4] >= 800) {
        member->caps[4] = 799;
    }
    if (member->caps[5] < 0) {
        member->caps[5] = 0;
    }
    if (member->caps[5] >= 800) {
        member->caps[5] = 799;
    }
    if (member->rank < 0) {
        member->rank = 0;
    }
    if (member->rank >= 8) {
        member->rank = 7;
    }
    for (i = 0; i < 6; i++) {
        if (member->skills[i] < 0) {
            member->skills[i] = 0;
        }
        if (member->skills[i] >= 8) {
            member->skills[i] = 7;
        }
    }
    if (member->bonus[0] < (-10)) {
        member->bonus[0] = -10;
    }
    if (member->bonus[0] >= 11) {
        member->bonus[0] = 10;
    }
    if (member->bonus[4] < (-10)) {
        member->bonus[4] = -10;
    }
    if (member->bonus[4] >= 11) {
        member->bonus[4] = 10;
    }
    if (member->bonus[1] < (-10)) {
        member->bonus[1] = -10;
    }
    if (member->bonus[1] >= 11) {
        member->bonus[1] = 10;
    }
    if (member->bonus[2] < (-10)) {
        member->bonus[2] = -10;
    }
    if (member->bonus[2] >= 11) {
        member->bonus[2] = 10;
    }
    if (member->bonus[3] < (-10)) {
        member->bonus[3] = -10;
    }
    if (member->bonus[3] >= 11) {
        member->bonus[3] = 10;
    }
    if (member->extra < 0) {
        member->extra = 0;
    }
    if (member->extra >= 8) {
        member->extra = 7;
    }
}
