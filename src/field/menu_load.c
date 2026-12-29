/* Loading the menu's resources, applying what it changed, and the party set up for testing. */
#include "common.h"
#include "field_heap.h"
#include "slots.h"
#include "field_skill.h"
#include "field_item.h"
#include "field_member.h"
#include "field_save.h"

/* when the read is done, moves the file to the menu's static memory */
#define MENU_TAKE_FILE(table) \
    read = gMenuResourceReads[gMenuResourceReadStep - 2]; \
    if (FieldReadState(read) == 2) { \
        s32 size; \
        size = FieldReadSectors(read) << 11; \
        buffer = FieldStaticAlloc32(size); \
        data = FieldReadData(read); \
        (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5); \
        FieldHeapFree(data); \
        table = buffer; \
        FieldReadFree(read); \
        gMenuResourceReadStep++; \
    }

/* what a member joins with */
typedef struct {
    s32 exp;
    s16 equip[MEMBER_EQUIP_COUNT];
    u8 unk10[0x40];
} MemberStart;

/* what a member has at one level; 99 of them for each of the first seven */
typedef struct {
    s32 exp;
    u16 hp;
    u16 mp;
    u16 sp;
    u16 stat[6];
    u8 skillMax;
    u8 unk17;
} MemberLevel;

extern s32 FieldAfsLoadPartitionRetry(s32, s32, s32, s32);
/* files loaded one after another into one buffer */
extern s32 gMenuFileBuffer;
extern s32 gMenuFilePartition;
extern s32 gMenuFileBufferUsed;
extern u8 *gTextBufferBlock;
extern u8 *gTextWork;
extern u8 *gMcWork;
extern u8 *gFieldCompassSprites;
extern u8 *gCompassTextBuffer;
extern u8 *gMsgBuiltBuffer;
extern u8 *gPartyInitBuffer;
extern s8 gMenuResourceReadStep;
extern s32 gMenuResourceReads[11];
extern s32 gFieldMenuDir;
extern s32 gMsgFaceData;
extern s32 gFontCharCount;
extern MemberStart *gMemberStartTable;
extern SetSkillEffect *gSetSkillTable;
extern SkillRecord *gSkillTable;
extern ItemRecord *gItemTable;
extern MemberLevel *gMemberLevelTable;
extern void *gFontGlyphData;
extern void *gFontCharCodes;
extern void *gFontGlyphMargins;
extern void *FieldHeapAlloc(s32 size);
extern s32 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 read);
extern s32 FieldReadSectors(s32 read);
extern void *FieldReadData(s32 read);
extern s32 FieldReadFree(s32 read);
extern void FieldHeapFree(void *data);
extern void *FieldStaticAlloc32(s32 size);
extern u16 gMemberNameDefaults[][9];
extern s32 gFieldProgramArg;
extern s32 FieldIniExpGet(void);
extern SaveMember *MemberEquip(SaveMember *member, s8 stat, s16 amount, s32 arg3);
extern s8 gDebugEnabled;
extern s32 FieldIniAllItemsGet(void);
extern void EvtScnrFlagSet(s32, s32);
extern void SaveGameApply(s32);
extern s32 FieldIniGoldGet(s32);
extern s32 FieldIniSkillPointsGet();
extern s32 FieldIniMagicPointsGet();
extern u8 gMenuLoadedSet;
extern s32 gFieldArgData;

/* loads a partition's directory after the ones before it and returns its number */
s32 MenuLoadPartition(char *name, s32 count) {
    s32 slot;

    FieldAfsLoadPartitionRetry(gMenuFilePartition, (s32) name, gMenuFileBuffer + gMenuFileBufferUsed, count);
    gMenuFileBufferUsed += afsGetPartitionState(gMenuFilePartition);
    slot = gMenuFilePartition;
    gMenuFilePartition = slot + 1;
    return slot;
}

/* carves the text, card, compass and message buffers out of one block */
void TextBuffersAlloc(void) {
    u8 *p;

    gTextBufferBlock = FieldHeapAlloc(0x40000);
    (*(void *(**)(void *, s32, u32))memsetSlot)(gTextBufferBlock, 0, 0x40000);
    p = gTextBufferBlock;
    gTextWork = p;
    p += 0x2D000;
    gMcWork = p;
    p += 0x400;
    gFieldCompassSprites = p;
    p += 0x400;
    gCompassTextBuffer = p;
    p += 0x400;
    gMsgBuiltBuffer = p;
    p += 0x400;
    gPartyInitBuffer = p;
}

/* one step of loading the menu's files and tables; 1 when all are in */
s32 MenuLoadResourcesStep(void) {
    s32 read;
    void *data;
    void *buffer;
    s32 unused[8];
    switch (gMenuResourceReadStep) {
        case 0:
            gMenuFileBuffer = (s32) FieldStaticAlloc32(0x118);
            gMenuFilePartition = 0xA0;
            gMenuFileBufferUsed = 0;
            TextBuffersAlloc();
            gMsgFaceData = (s32) FieldStaticAlloc32(0x49000);
            gSaveData = FieldStaticAlloc32(0x678);
            gMembers = FieldStaticAlloc32(0x57C);
            (*(void (**)(s32 *, s32, s32))memsetSlot)(gSaveData, 0, 0x678);
            (*(void (**)(s32 *, s32, s32))memsetSlot)(gMembers, 0, 0x57C);
            gdFsSetDir(gFieldMenuDir);
            MenuLoadPartition(STR_00240E80, 0xB);
            MenuLoadPartition(STR_00240E90, 0xC);
            MenuLoadPartition(STR_00240EA0, 0x15);
            MenuLoadPartition(STR_00240EB0, 1);
            MenuLoadPartition(STR_00240EC0, 9);
            gMenuResourceReadStep++;
            break;
        case 1:
            gMenuResourceReads[0] = FieldReadStart(0xA0, 0, FieldHeapAlloc);
            gMenuResourceReads[1] = FieldReadStart(0xA0, 1, FieldHeapAlloc);
            gMenuResourceReads[2] = FieldReadStart(0xA0, 2, FieldHeapAlloc);
            gMenuResourceReads[3] = FieldReadStart(0xA0, 3, FieldHeapAlloc);
            gMenuResourceReads[4] = FieldReadStart(0xA0, 4, FieldHeapAlloc);
            gMenuResourceReads[5] = FieldReadStart(0xA0, 5, FieldHeapAlloc);
            gMenuResourceReads[6] = FieldReadStart(0xA0, 6, FieldHeapAlloc);
            gMenuResourceReads[7] = FieldReadStart(0xA0, 7, FieldHeapAlloc);
            gMenuResourceReads[8] = FieldReadStart(0xA0, 8, FieldHeapAlloc);
            gMenuResourceReads[9] = FieldReadStart(0xA0, 9, FieldHeapAlloc);
            gMenuResourceReads[10] = FieldReadStart(0xA0, 10, FieldHeapAlloc);
            gMenuResourceReadStep++;
            break;
        case 2:
            MENU_TAKE_FILE(gMemberStartTable)
            break;
        case 3:
            MENU_TAKE_FILE(gMemberLevelTable)
            break;
        case 4:
            MENU_TAKE_FILE(gSkillBookTable)
            break;
        case 5:
            MENU_TAKE_FILE(gMemberSkillTable)
            break;
        case 6:
            MENU_TAKE_FILE(gSkillTable)
            break;
        case 7:
            MENU_TAKE_FILE(gSetSkillBookTable)
            break;
        case 8:
            MENU_TAKE_FILE(gSetSkillTable)
            break;
        case 9:
            {
                s32 state = FieldReadState(gMenuResourceReads[gMenuResourceReadStep - 2]);

                if (state == 2) {
                    read = gMenuResourceReads[gMenuResourceReadStep - 2];
                    state = FieldReadState(read);
                    if (state == 2) {
                        s32 size;

                        size = FieldReadSectors(read) << 11;
                        buffer = FieldStaticAlloc32(size);
                        data = FieldReadData(read);
                        (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                        FieldHeapFree(data);
                        gItemTable = buffer;
                        FieldReadFree(read);
                        gMenuResourceReadStep++;
                    }
                }
            }
            break;
        case 10:
            read = gMenuResourceReads[gMenuResourceReadStep - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                (*(void (**)(s32 *, s32, s32))memsetSlot)(buffer, 0, size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gFontGlyphData = buffer;
                FieldReadFree(read);
                gMenuResourceReadStep++;
            }
            break;
        case 11:
            read = gMenuResourceReads[gMenuResourceReadStep - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                (*(void (**)(s32 *, s32, s32))memsetSlot)(buffer, 0, size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gFontCharCodes = buffer;
                gFontCharCount = size;
                FieldReadFree(read);
                gMenuResourceReadStep++;
            }
            break;
        case 12:
            read = gMenuResourceReads[gMenuResourceReadStep - 2];
            if (FieldReadState(read) == 2) {
                s32 size;
                size = FieldReadSectors(read) << 11;
                buffer = FieldStaticAlloc32(size);
                (*(void (**)(s32 *, s32, s32))memsetSlot)(buffer, 0, size);
                data = FieldReadData(read);
                (*(void (**)(s32 *, void *, s32))njMemCopy32Slot)(buffer, data, size >> 5);
                FieldHeapFree(data);
                gFontGlyphMargins = buffer;
                FieldReadFree(read);
                gMenuResourceReadStep++;
            }
            break;
    }
    if (gMenuResourceReadStep == 0xD) {
        gMenuResourceReadStep = 0;
        return 1;
    }
    return 0;
}

/* rebuilds the members' records from what the save keeps of them */
void MenuCommitPartyChanges(void) {
    SaveMember *member;
    MemberStart *start;
    MemberLevel *level = gMemberLevelTable;
    s32 i;
    s32 j;
    s32 exp;

    for (i = 0, member = gMembers, start = gMemberStartTable; i < 13; start++, i++, member++) {
        exp = start->exp;
        {
            u16 *name = gMemberNameDefaults[i];

            for (j = 0; j < 9; j++) {
                ((u16 *) member->name)[j] = name[j];
            }
        }
        level = gMemberLevelTable;
        if (i < 7) {
            level += i * 99;
        }
        member->exp = exp;
        if (gDebugEnabled == 1 && !(gFieldProgramArg & 0x10)) {
            member->exp += FieldIniExpGet();
        }
        exp = member->exp;
        if (exp > 9999998) {
            member->exp = 9999999;
            exp = 9999999;
        }
        member->maxHp = level->hp;
        member->maxMp = level->mp;
        member->maxSp = level->sp;
        member->str = level->stat[0];
        member->sta = level->stat[1];
        member->agi = level->stat[2];
        member->run = level->stat[3];
        member->mgp = level->stat[4];
        member->mrg = level->stat[5];
        member->skillMax = level->skillMax;
        member->level = 1;
        level++;
        j = 0;
        do {
            if (member->exp < level->exp) {
                break;
            }
            member->level++;
            member->maxHp += level->hp;
            member->maxMp += level->mp;
            member->maxSp += level->sp;
            member->str += level->stat[0];
            member->sta += level->stat[1];
            member->agi += level->stat[2];
            member->run += level->stat[3];
            member->mgp += level->stat[4];
            member->mrg += level->stat[5];
            member->skillMax += level->skillMax;
            level++;
        } while (++j < 98);
        member->hp = member->maxHp;
        member->mp = member->maxMp;
        member->sp = member->maxSp;
        member->nextExp = level->exp - member->exp;
        member->resistFire = 0;
        member->resistIce = 0;
        member->resistWind = 0;
        member->resistEarth = 0;
        member->resistThunder = 0;
        member->resistStatus = 0;
        member->status = 0;
        member->ai = 0;
        for (j = 0; j < 6; j++) {
            switch ((u32)j) {
            case 0:
                member = MemberEquip(member, j, start->equip[0], 2);
                break;
            case 1:
                member = MemberEquip(member, j, start->equip[1], 2);
                break;
            case 2:
                member = MemberEquip(member, j, start->equip[2], 2);
                break;
            case 3:
                member = MemberEquip(member, j, start->equip[3], 2);
                break;
            case 4:
                member = MemberEquip(member, j, start->equip[4], 2);
                break;
            case 5:
                member = MemberEquip(member, j, start->equip[5], 2);
                break;
            }
        }
        for (j = 0; j < 6; j++) {
            member->skillItem[j] = 0;
            member->skillNo[j] = 0;
        }
    }
}

/* ten of every item that can be used or worn, when FIELD.INI asks */
void DebugGiveAllItems(void) {
    SaveStatus *save = gSaveData;
    ItemRecord *item = gItemTable;
    s32 i;

    if (!(gFieldProgramArg & 1) && gDebugEnabled == 1 && FieldIniAllItemsGet() != 0) {
        item++;
        i = 1;
        do {
            do {
                if (item->equip != 0xFFFFFFFF || item->use != item->equip) {
                    if ((u32)(i - 0x2C3) > 1) {
                        save->itemCount[i] = 10;
                    }
                } else {
                    save->itemCount[i] = 0;
                }
                item++;
            } while (0);
            i++;
        } while (i < 800);
        save->playFrames = 0;
    }
}

/* the party at the start: from the save, or what testing sets up */
void FieldStartupPartySetup(void) {
    SaveStatus *save = gSaveData;
    s32 gold;
    s32 skillPoints;
    s32 magicPoints;
    if (syCblCheckBroadcast() == 2) {
        EvtScnrFlagSet(0x8CA, 1);
    }
    MenuCommitPartyChanges();
    if (gFieldProgramArg & 1) {
        SaveGameApply(gFieldArgData);
        gMenuLoadedSet = 0xFF;
        if (++save->continues > 9999998) {
            save->continues = 9999999;
        }
        if (syCblCheckBroadcast() == 2) {
            EvtScnrFlagSet(0x8CA, 1);
        }
    } else
        if (gFieldProgramArg & 0x10) {
        save->gold = 200;
        save->skillPoints = 100;
        save->magicPoints = 50;
        save->itemCount[106] = 3;
        save->itemCount[126] = 2;
        save->itemCount[105] = 1;
        save->itemCount[123] = 1;
    } else {
        DebugGiveAllItems();
        if (gDebugEnabled == 1) {
            gold = FieldIniGoldGet(1);
            gSaveData->gold = gold;
            if (gold > 9999998) {
                gSaveData->gold = 9999999;
            }
            skillPoints = FieldIniSkillPointsGet();
            gSaveData->skillPoints = skillPoints;
            if (skillPoints > 99998) {
                gSaveData->skillPoints = 99999;
            }
            magicPoints = FieldIniMagicPointsGet();
            gSaveData->magicPoints = magicPoints;
            if (magicPoints > 99998) {
                gSaveData->magicPoints = 99999;
            }
        }
    }
}
