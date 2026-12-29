#include "common.h"
#include "slots.h"

extern s32 SndLoadCommonBank();
extern s32 SndLoadFieldBank();
extern s32 ScriptFlagTestBit();
extern s32 FieldAfsLoadPartitionRetry();
extern void *ChrModelCreate();
extern s32 FieldPartyTexLoad();
extern s32 FieldPartyModelDataLoad();
extern s32 PartyHasMember();
extern s32 gFieldDataDir;
extern s32 gFieldPartyFileNames;
extern s32 gFieldPartyModelSlots;
extern s32 D_248700;

void FieldPartyModelLoad(s32 arg0, s32 arg1, s32 arg2) {
    u8 sp[16];
    s32 *temp_a2;
    void *temp_v0;
    temp_v0 = &gFieldPartyModelSlots;
    ;
    *((s8 *) (((u8 *) ((arg2 * 0x1C) + temp_v0)) + 1)) = 1;
    *((s8 *) (((u8 *) ((arg2 * 0x1C) + temp_v0)) + 2)) = (s8) (arg0 & 1);
    temp_a2 = (s32 *) ((arg1 * 4) + ((u8 *) (&gFieldPartyFileNames)));
    *((s8 *) (((u8 *) ((arg2 * 0x1C) + temp_v0)) + 0)) = arg1;
    *((s8 *) (((u8 *) ((arg2 * 0x1C) + temp_v0)) + 3)) = 1;
    strcpy(sp, *temp_a2);
    (*((s32 (**)(void *, s32 *)) strcatSlot))(sp, STR_00244E88);
    gdFsSetDir(gFieldDataDir);
    FieldAfsLoadPartitionRetry(0x82, sp, &D_248700, 3);
    if (((arg1 == 3) && (PartyHasMember(2) != 0)) && (ScriptFlagTestBit(0x19, 3, 1) != 0)) {
        SndLoadFieldBank();
    } else {
        SndLoadCommonBank(arg1);
    }
    FieldPartyTexLoad(arg0, arg1, arg2);
    *((s16 *) (((u8 *) ChrModelCreate(FieldPartyModelDataLoad(arg0, arg1, arg2))) + 2)) = (s16) arg1;
}
