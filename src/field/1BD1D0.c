#include "common.h"
#include "slots.h"
#include "save_file.h"
#include "field_save.h"

extern void EvtScnrFlagSet(s32, s32);
extern void SaveGameApply(SaveFile *);
extern void MenuCommitPartyChanges();
extern void DebugGiveAllItems();
extern s32 FieldIniGoldGet(s32);
extern s32 FieldIniSkillPointsGet();
extern s32 FieldIniMagicPointsGet();
extern u8 gMenuLoadedSet;
extern s8 gDebugEnabled;
extern s32 gFieldProgramArg;

/* the party, the money and the items the field starts with: the save's, a new game's or, for testing, the settings file's */
void FieldStartupPartySetup(void) {
    SaveStatus *save = gSaveData;

    if ((*(s32 (**)()) syCblCheckBroadcastSlot)() == 2) {
        EvtScnrFlagSet(0x8CA, 1);
    }
    MenuCommitPartyChanges();
    if (gFieldProgramArg & 1) {
        SaveGameApply(gFieldArgData);
        gMenuLoadedSet = 0xFF;
        save->continues++;
        if (save->continues > 9999998) {
            save->continues = 9999999;
        }
        if ((*(s32 (**)()) syCblCheckBroadcastSlot)() == 2) {
            EvtScnrFlagSet(0x8CA, 1);
        }
    } else if (gFieldProgramArg & 0x10) {
        save->gold = 200;
        save->skillPoints = 100;
        save->magicPoints = 50;
        save->itemCount[0x6A] = 3;
        save->itemCount[0x7E] = 2;
        save->itemCount[0x69] = 1;
        save->itemCount[0x7B] = 1;
    } else {
        DebugGiveAllItems();
        if (gDebugEnabled == 1) {
            gSaveData->gold = FieldIniGoldGet(1);
            if (gSaveData->gold > 9999998) {
                gSaveData->gold = 9999999;
            }
            gSaveData->skillPoints = FieldIniSkillPointsGet();
            if (gSaveData->skillPoints > 99998) {
                gSaveData->skillPoints = 99999;
            }
            gSaveData->magicPoints = FieldIniMagicPointsGet();
            if (gSaveData->magicPoints > 99998) {
                gSaveData->magicPoints = 99999;
            }
        }
    }
}
