#include "common.h"
#include "slots.h"

typedef struct {
    s32 id;
    s32 count;
    u8 pad08[0x18];
} BattleGroup;

/* what the field hands the battle overlay: FieldBattleParamsFill fills it */
typedef struct {
    u8 pad00[0x34];
    s32 groupCount;
    BattleGroup groups[4];
    u8 padB8[0x128];
    s32 result;
    u8 pad1E4[0x3C];
    void *files;
} BattleParams;

typedef struct {
    s16 id;
    u8 pad2[2];
    u8 left;
    u8 pad5[3];
    s32 actor;
    u8 padC[4];
} MonsterEntry;

typedef struct {
    u8 pad0[8];
    s16 flag;
    u8 padA[0xA];
    MonsterEntry entries[4];
} MonsterGroup;

/* the field's record of the monsters that were met */
typedef struct {
    u8 pad0[8];
    u16 flags;
    u8 padA[2];
    s32 enemy;
    u8 pad10[0x3C];
    MonsterGroup *group;
} Encounter;

typedef struct {
    u8 pad0[0x10];
    s32 battles;
    s32 wins;
} SaveData;

extern void SndSetVolume(s32, s32, s32);
extern s32 SndAlloc(s16);
extern void SndPlay(s32, s32);
extern s32 SndFree(s32);
extern void EvtScnrFlagSet(u16, s32);
extern s32 EvtScnrFlagGet(s32);
extern void SndLoadGroupBank(s32);
extern void SndResumeAmbient(void);
extern s32 SndAmbientTick(void);
extern s32 SndGetStreamHandle(void);
extern void SndSaveAmbientAndStop(void);
extern void MenuTextReset(void);
extern void MenuFreeTextures(s32);
extern void MenuLoadFaceTextures(s32);
extern void FldMoveCmdGlobalAdd12(s32, f32);
extern void FldMoveCmdGlobalAdd22(s32, s32);
extern s32 FieldVSyncInstall(void);
extern void func_001FADD8(void);
extern s32 FieldBattleProgramLoad(void);
extern void FieldBattleRun(void);
extern void FieldBattleLoadTick(void);
extern s32 FieldBattleTransitionTick(void);
extern void FieldMapCacheFree(void);
extern void FieldMapFreeKeptFiles(void);
extern s32 FieldMapKeptFilesLoad(void);
extern void FieldSetState(s32);
extern s32 ScriptFlagTestBit(s32, s32, s32);
extern void ScriptFlagsSet(s32, s32, s32);
extern s32 FieldPartyExtraTexRelease(void);
extern s32 FieldPartyExtraTexReload(void);
extern void CamMatrixStackInit(void);
extern s32 FldBgReset(void);
extern s32 FldBgReadFile(void);
extern void func_002220E8(void);
extern void func_00233A28(void);
extern void TexEntriesPin(void);
extern void TexEntriesUnpin(void);
extern s32 gSndGroupBankId;
extern s8 D_00238D56;
extern BattleParams *gBattleParams;
extern Encounter *gBattleEncounter;
extern s32 gBattleLoadStep;
extern u32 D_00239450;
extern s32 D_00239454;
extern s8 gFieldExit;
extern s8 gFieldNextProgram;
/* gBattleDataBuffer; its name orders the registers of FieldStateBattle, so it
 stays an address here */
/* keep: D_0023A238 */
extern void *D_0023A238;
extern s32 gFieldMapDir;
extern SaveData *gSaveData;
extern s32 D_002471E8;
extern s32 D_002471EC;
extern s32 D_002471F0;
extern s32 D_002471F4;
extern s32 D_002471F8;
extern s32 D_002471FC;

/* state 3: a battle, from the fade out of the field to the fade back in */
void FieldStateBattle(void) {
    s32 i;

    switch (D_00239450) {
    case 0:
        SndSaveAmbientAndStop();
        SndSetVolume(SndGetStreamHandle(), 0, 10);
        gBattleLoadStep = 0;
        ScriptFlagsSet(0x1A, 7, 1);
        FieldBattleProgramLoad();
        syMallocStat(&D_002471E8, &D_002471EC);
        FldBgReset();
        if (++gSaveData->battles > 9999998) {
            gSaveData->battles = 9999999;
        }
        MenuFreeTextures(6);
        FieldMapFreeKeptFiles();
        FieldMapCacheFree();
        FieldPartyExtraTexRelease();
        syMallocStat(&D_002471E8, &D_002471EC);
        D_0023A238 = (void *)memAlloc(0x200000);
        syMallocStat(&D_002471E8, &D_002471EC);
        if (D_002471E8 != D_002471EC) {
            func_001FADD8();
        }
        D_00239450 = 1;
        D_00239454 = 0;
    case 1:
        if (D_00239454 == 1 && ScriptFlagTestBit(0x1F, 5, 0) != 0) {
            D_002471FC = SndAlloc(0xF);
            SndPlay(D_002471FC, 0xF);
        }
        if (FieldBattleTransitionTick() != 0) {
            /* matching quirk: the do/while */
            do {
                D_00239454 = 0;
                D_00239450++;
            } while (0);
        }
        FieldBattleLoadTick();
        D_002471F8 = 30;
        D_00239454++;
        break;
    case 2:
        FieldBattleLoadTick();
        if (D_002471F8 == 30) {
            D_002471F8 = 29;
            SndSetVolume(D_002471FC, 0, 0xB4);
        }
        if (gBattleLoadStep != 3) {
            break;
        }
        if (--D_002471F8 > 0) {
            break;
        }
        SndFree(SndGetStreamHandle());
        D_00238D56 = 0;
        gBattleParams->files = D_0023A238;
        gBattleLoadStep = 0;
        D_00239454 = 0;
        D_00239450++;
    case 3:
        TexEntriesPin();
        func_00233A28();
        syMallocStat(&D_002471F0, &D_002471F4);
        {
            s32 changed = 0;

            if (D_002471F0 != D_002471E8) {
                changed++;
            }
            if (D_002471F4 != D_002471EC) {
                changed++;
            }
            if (changed != 0) {
                func_001FADD8();
            }
        }
        njSetVSyncFunction(0);
        FieldBattleRun();
        CamMatrixStackInit();
        SndLoadGroupBank(gSndGroupBankId);
        TexEntriesUnpin();
        FieldVSyncInstall();
        D_0023A238 = 0;
        {
            s32 result = gBattleParams->result;
            /* matching quirk: three tests, not joined */
            if (result != 0) {
                if (result >= 1) {
                    if (result <= 2) {
                        gFieldExit = 1;
                        gFieldNextProgram = 3;
                        for (i = 9; i >= 0; i--) {
                            vmsLcdUpdateBoot();
                        }
                        return;
                    }
                }
            }
        }
        if (EvtScnrFlagGet(0x8F0) != 1 && EvtScnrFlagGet(0x8DF) != 1) {
            FldMoveCmdGlobalAdd22(0, 0x3C);
            FldMoveCmdGlobalAdd22(1, 0x3C);
            FldMoveCmdGlobalAdd22(2, 0x3C);
            FldMoveCmdGlobalAdd22(3, 0x3C);
            FldMoveCmdGlobalAdd12(0x1E, 0.0f);
        }
        func_002220E8();
        ScriptFlagsSet(0x1A, 7, 2);
        D_00239450++;
        break;
        case 4: {
            s32 enemy;
            s32 count;
            MonsterGroup *group;

            i = 0;
            (*(void (**)(s32, s32)) func_002510C0_4Slot)(0xF, 6);
            SndResumeAmbient();
            func_00233A28();
            MenuTextReset();
            MenuLoadFaceTextures(0);
            gdFsSetDir(gFieldMapDir);
            enemy = 0;
            group = gBattleEncounter->group;
            D_00239454 = 0;
            for (; i < gBattleParams->groupCount; i++) {
                if (group->entries[i].actor != 0 && (count = gBattleParams->groups[i].count) > 0) {
                    enemy = group->entries[i].actor;
                    break;
                }
            }
            if (enemy == 0) {
                gBattleEncounter->flags &= ~1;
            } else {
                gBattleEncounter->enemy = enemy;
            }
            for (i = 0; i < gBattleParams->groupCount; i++) {
                if (group->entries[i].actor != 0) {
                    count = gBattleParams->groups[i].count;

                    group->entries[i].left = count;
                    D_00239454 += count;

                }
            }
            if (D_00239454 == 0) {
                gBattleEncounter->flags &= ~3;
                /* matching quirk: the do/while */
                do {
                    s16 id = group->flag;
                    u16 flag = group->flag;
                    if (id != 0) {
                        if (id <= 1000) {
                            EvtScnrFlagSet((u16)(flag + 0xF80), 1);
                        } else {
                            EvtScnrFlagSet((u16)(flag + 0x618), 1);
                        }
                    }
                } while (0);
            } else {
                if (++gSaveData->wins > 9999998) {
                    gSaveData->wins = 9999999;
                }
            }
            D_00239450++;
        }
    case 5:
        if (FieldMapKeptFilesLoad() == 0) {
            break;
        }
        D_00239450++;
    case 6:
        if (FldBgReadFile() == 0) {
            break;
        }
        D_00239450++;
    case 7:
        FieldPartyExtraTexReload();
        D_00239450++;
    case 8:
        if (SndAmbientTick() != 0) {
            D_00239450 = 0;
            ScriptFlagsSet(0x1A, 7, 0);
            FieldSetState(2);
        }
        break;
    }
}
