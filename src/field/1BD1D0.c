#include "common.h"
#include "slots.h"

extern void EvtScnrFlagSet(s32, s32);
extern void MenuCommitPartyChanges();
extern void DebugGiveAllItems();
extern void SaveGameApply(s32);
extern s32 FieldIniGoldGet(s32);
extern s32 FieldIniSkillPointsGet();
extern s32 FieldIniMagicPointsGet();
extern u8 gMenuLoadedSet;
extern s8 gDebugEnabled;
extern void *gSaveData[];
extern s32 gFieldArgData;
extern s32 gFieldProgramArg;

void FieldStartupPartySetup(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    void *temp_s0;
    temp_s0 = gSaveData[0];
    if ((*((s32 (**)()) syCblCheckBroadcastSlot))() == 2) {
        EvtScnrFlagSet(0x8CA, 1);
    }
    MenuCommitPartyChanges();
    if (gFieldProgramArg & 1) {
        SaveGameApply(gFieldArgData);
        gMenuLoadedSet = 0xFF;
        temp_v0 = (*((s32 *) (((u8 *) temp_s0) + 0x1C))) + 1;
        *((s32 *) (((u8 *) temp_s0) + 0x1C)) = temp_v0;
        if (temp_v0 > 0x98967E) {
            *((s32 *) (((u8 *) temp_s0) + 0x1C)) = 0x98967F;
        }
        if ((*((s32 (**)()) syCblCheckBroadcastSlot))() == 2) {
            EvtScnrFlagSet(0x8CA, 1);
        }
    } else
        if (gFieldProgramArg & 0x10) {
        *((s32 *) (((u8 *) temp_s0) + 4)) = 0xC8;
        *((s32 *) (((u8 *) temp_s0) + 8)) = 0x64;
        *((s32 *) (((u8 *) temp_s0) + 0xC)) = 0x32;
        *((s8 *) (((u8 *) temp_s0) + 0x8E)) = 3;
        *((s8 *) (((u8 *) temp_s0) + 0xA2)) = 2;
        *((s8 *) (((u8 *) temp_s0) + 0x8D)) = 1;
        *((s8 *) (((u8 *) temp_s0) + 0x9F)) = 1;
    } else {
        DebugGiveAllItems();
        if (gDebugEnabled == 1) {
            temp_v0_2 = FieldIniGoldGet(1);
            *((s32 *) (((u8 *) gSaveData[0]) + 4)) = temp_v0_2;
            if (temp_v0_2 > 0x98967E) {
                *((s32 *) (((u8 *) gSaveData[0]) + 4)) = 0x98967F;
            }
            temp_v0_3 = FieldIniSkillPointsGet();
            *((s32 *) (((u8 *) gSaveData[0]) + 8)) = temp_v0_3;
            if (temp_v0_3 > 0x1869E) {
                *((s32 *) (((u8 *) gSaveData[0]) + 8)) = 0x1869F;
            }
            temp_v0_4 = FieldIniMagicPointsGet();
            *((s32 *) (((u8 *) gSaveData[0]) + 0xC)) = temp_v0_4;
            if (temp_v0_4 > 0x1869E) {
                *((s32 *) (((u8 *) gSaveData[0]) + 0xC)) = 0x1869F;
            }
        }
    }
}
