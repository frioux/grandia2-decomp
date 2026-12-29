#include "common.h"
#include "field_member.h"
#include "field_debug.h"
#include "slots.h"

extern s32 gDebugStatusMember; /* member shown */

/* prints one party member's saved data */
void DebugMemberStatsDraw(void) {
    SaveMember *member = gMembers;
    s32 line = 0x14;
    s32 i;

    member += gDebugStatusMember;

    njPrint(0x30004, STR_0023E5D0, member->level);
    njPrint(0x170004, STR_0023E5E0, member->ai);
    njPrint(0x30005, STR_0023E5F8, member->exp);
    njPrint(0x170005, STR_0023E608, member->nextExp);
    njPrint(0x30006, STR_0023E618);
    njPrintB(0xF0006, member->status, 8);
    njPrint(0x30007, STR_0023E628, member->maxHp);
    njPrint(0x170007, STR_0023E638, member->hp);
    njPrint(0x30008, STR_0023E648, member->maxMp);
    njPrint(0x170008, STR_0023E658, member->mp);
    njPrint(0x30009, STR_0023E668, member->maxSp);
    njPrint(0x170009, STR_0023E678, member->sp);
    njPrintColor(0xFFC0C000);
    njPrint(0x3000A, STR_0023E688, member->str);
    njPrint(0x3000B, STR_0023E698, member->sta);
    njPrint(0x3000C, STR_0023E6A8, member->agi);
    njPrint(0x3000D, STR_0023E6B8, member->run);
    njPrint(0x3000E, STR_0023E6C8, member->mgp);
    njPrint(0x3000F, STR_0023E6D8, member->mrg);
    njPrint(0x17000A, STR_0023E6E8, member->ofe);
    njPrint(0x17000B, STR_0023E6F8, member->def);
    njPrint(0x17000C, STR_0023E708, member->act);
    njPrint(0x17000D, STR_0023E718, member->mov);
    njPrint(0x17000E, STR_0023E728, member->mofs);
    njPrint(0x17000F, STR_0023E738, member->mdef);
    njPrintColor(0xFFC0C0C0);
    njPrint(0x30010, STR_0023E748, member->equip[0]);
    njPrint(0x30011, STR_0023E760, member->equip[1]);
    njPrint(0x30012, STR_0023E778, member->equip[2]);
    njPrint(0x170010, STR_0023E790, member->equip[3]);
    njPrint(0x170011, STR_0023E7A8, member->equip[4]);
    njPrint(0x170012, STR_0023E7C0, member->equip[5]);
    njPrintColor(0xFFC0C000);
    njPrint(0x30013, STR_0023E7D8, member->skillMax);
    for (i = 0; i < 5; i++) {
        njPrint(line | 0x30000, STR_0023E7F0, i, member->skillItem[i]);
        njPrint(line++ | 0x170000, STR_0023E808, i, member->skillNo[i]);
    }
    njPrintColor(0xFFC0C0C0);
    njPrint(line++ | 0x30000, STR_0023E820, member->resistFire);
    njPrint(line++ | 0x30000, STR_0023E838, member->resistWind);
    njPrint(line++ | 0x30000, STR_0023E850, member->resistEarth);
    njPrint(line++ | 0x30000, STR_0023E868, member->resistThunder);
    njPrint(line++ | 0x30000, STR_0023E880, member->resistIce);
    njPrint(line | 0x30000, STR_0023E898);
    njPrintB(line++ | 0xF0000, member->resistStatus, 8);
    line -= 6;
    njPrint(line++ | 0x170000, STR_0023E8A8, member->fire);
    njPrint(line++ | 0x170000, STR_0023E8C0, member->wind);
    njPrint(line++ | 0x170000, STR_0023E8D8, member->earth);
    njPrint(line++ | 0x170000, STR_0023E8F0, member->thunder);
    njPrint(line++ | 0x170000, STR_0023E908, member->blizzard);
    njPrint(line++ | 0x170000, STR_0023E920, member->water);
    njPrint(line++ | 0x170000, STR_0023E938, member->bomb);
    njPrint(line++ | 0x170000, STR_0023E950, member->forest);
    njPrintColor(0xFFC0C000);
    njPrintColor(0xFFC0C0C0);
}
