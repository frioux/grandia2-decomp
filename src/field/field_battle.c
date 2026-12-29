/* Handing over to a battle: its parameters, loading the battle program and running it. */
#include "common.h"
#include "slots.h"
#include "field_read.h"
#include "field_heap.h"
#include "field_tenant.h"
#include "field_party.h"
#include "field_mdlpool.h"
#include "field_light.h"
#include "field_map.h"
#include "field_camera.h"
#include "field_save.h"

typedef struct {
    s32 id;
    NJS_OBJECT *tree;
    TexList *textures;
} BattleMember;

/* one kind of enemy: its model and the motions its other forms need */
typedef struct {
    s32 id;
    s32 count;
    NJS_OBJECT *tree;
    TexList *textures;
    void *motion1;
    void *shape1;
    void *motion2;
    void *shape2;
} BattleGroup;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

/* What the field hands the battle overlay; FieldBattleParamsFill fills it.
 * The overlay's view of it is BtlHandoff (include/btl_handoff.h). */
typedef struct {
    s32 memberCount;
    BattleMember members[4];
    s32 groupCount;
    BattleGroup groups[4];
    TexList *commonTextures;    /* of the treasure pool's models */
    NJS_OBJECT *commonTrees[70]; /* by model number */
    TexList *faceTextures;
    TexList *menuTextures;
    s32 formation;
    s32 result;
    void *tables[9];            /* the members', items' and skills' tables */
    SaveStatus *save;
    s32 sky;
    void *font;
    s32 mapBattle[3];           /* MapConfig's */
    void *buffer;
    void *fontMargins;
} BattleParams;

/* the name orders the registers of FieldStateBattle */
extern void *gBattleBuffer;
extern s32 EvtScnrFlagGet(s32);
extern FieldActor *PartyMemberGet(s32);
extern MapConfig *MapConfigGet(void);
extern PoolModel *FldTreasureModelFindById(s32);
extern ChrMotionEntry *ChrModelFindMotion(ChrModel *, s32);
extern s32 FldSkyParamsGet(void);
extern BattleParams *gBattleParams;
extern void *gFontGlyphData;
extern void *gFontGlyphMargins;
extern TexList msgFaceTexList;
extern TexList gMenuTexList;
extern u8 *gMemberStartTable;
extern u8 *gMembers;
extern u8 *gMemberLevelTable;
extern u8 *gItemTable;
extern u8 *gSkillBookTable;
extern u8 *gSetSkillBookTable;
extern u8 *gSkillTable;
extern u8 *gMemberSkillTable;
extern u8 *gSetSkillTable;
extern void FieldSetState(s32);
extern TenantChr *gBattleEncounter;
extern char gBattleProgramFileName[];
extern s32 gFieldProgramDir;
extern s32 gBattleProgramFile;
extern s32 gBattleProgramSize;
extern s32 gBattleProgramSectors;
extern s32 FieldGdFsOpen(char *, s32);
extern s32 gBattleLoadStep;
extern s32 gBattleDataRead;
extern void *FieldHeapAlloc(s32 size);
extern void FieldHeapFree(void *block);
extern void SndSetVolume(s32, s32, s32);
extern s32 SndAlloc(s16);
extern void SndPlay(s32, s32);
extern s32 SndFree(s32);
extern void EvtScnrFlagSet(u16, s32);
extern void SndLoadGroupBank(s32);
extern void SndResumeAmbient(void);
extern s32 SndAmbientTick(void);
extern s32 SndGetStreamHandle(void);
extern void SndSaveAmbientAndStop(void);
extern void MenuTextReset(void);
extern void MenuFreeTextures(s32);
extern void MenuLoadFaceTextures(s32);
extern void FldMoveCmdFadeLevel(s32, f32);
extern void FldMoveCmdHoldMember(s32, s32);
extern s32 FieldVSyncInstall(void);
extern void FieldMapCacheFree(void);
extern void FieldMapFreeKeptFiles(void);
extern s32 FieldMapKeptFilesLoad(void);
extern s32 ScriptFlagTestBit(s32, s32, s32);
extern void ScriptFlagsSet(s32, s32, s32);
extern s32 FieldPartyExtraTexRelease(void);
extern s32 FieldPartyExtraTexReload(void);
extern void CamMatrixStackInit(void);
extern s32 FldBgReset(void);
extern s32 FldBgReadFile(void);
extern void FogApply(void);
extern void FieldTexListInit(void);
extern void TexEntriesPin(void);
extern void TexEntriesUnpin(void);
extern s32 gSndGroupBankId;
extern s8 gChrTenantIconShown;
extern u32 gFieldBattleStep;
extern s32 gFieldBattleCounter;
extern s8 gFieldExit;
extern s8 gFieldNextProgram;
extern s32 gFieldMapDir;
extern s32 gFieldHeapFreeBeforeBattle;
extern s32 gFieldHeapLargestBeforeBattle;
extern s32 gFieldHeapFreeAfterBattle;
extern s32 gFieldHeapLargestAfterBattle;
extern s32 gFieldBattleFadeFrames;
extern s32 gFieldBattleStartSound;
extern s32 FieldGdFsRead(s32, s32, void *);
extern char gFieldRunProgramFileName[];
extern void MenuSetupStatusLabels();
extern void OccRotToVecStub(Vec *, Vec *);
extern void OccVecToRotStub(Vec *, Vec *);
extern void FldMoveCmdFadeColor(s32, s32);
extern void FieldDraw(void);
extern s32 CamScrExec(s32, FieldCamera *, s32);
extern void FadeSet(u32, f32);
extern s32 gFieldBattleTransitionKind;
extern s32 gFieldDrawSuppressed;
extern s32 gFieldBattleTransitionFrame;
extern s32 gBattleTransitionCamScript;
extern s32 gBattleTransitionCamScriptAlt;
extern f32 gBattleTransitionSavedAngle[2];
extern f32 gBattleTransitionSavedIntensity;
extern f32 gBattleTransitionSavedIntensityAlt;

s32 FieldBattleTransitionTick(void);

void FieldBattleParamsFree(void) {
    if (gBattleBuffer != 0) {
        (*(s32 (**)(s32))memFreeSlot)(gBattleBuffer);
    }
}

void FieldBattleStub(void) {
}

/* fills the block the battle overlay is given, for the fight with `enemy` */
void FieldBattleParamsFill(TenantChr *enemy) {
    TenantRecord *record;
    TenantPart *part;
    s32 groups;
    s32 count;
    s32 i;

    count = 0;
    gBattleParams->memberCount = 4;
    for (i = 0; i < 4; i++) {
        FieldActor *actor = PartyMemberGet(i);

        if (actor != 0 && EvtScnrFlagGet((u16)(actor->chrNo + 0x84F)) == 0) {
            gBattleParams->members[count].id = actor->chrNo;
            gBattleParams->members[count].tree = actor->model->source->tree;
            gBattleParams->members[count].textures = actor->model->source->textures;
            count++;
        }
    }
    gBattleParams->memberCount = count;
    record = enemy->record;
    gBattleParams->formation = record->formation;
    gBattleParams->groupCount = 4;
    groups = 0;
    for (i = 0, part = record->parts; i < 4; i++, part++) {
        ChrModel *model = part->model;
        ChrMotionEntry *entry;
        BattleGroup *to;

        if (model != 0) {
            to = &gBattleParams->groups[i];
            to->id = (s16)part->motion;
            to->count = part->curType;
            to->tree = model->source->tree;
            to->textures = model->source->textures;
            entry = ChrModelFindMotion(model, 1);
            to->motion1 = entry->motion;
            to->shape1 = entry->shape;
            entry = ChrModelFindMotion(model, 2);
            to->motion2 = 0;
            to->shape2 = 0;
            if (entry != 0 || (entry = ChrModelFindMotion(model, 3)) != 0) {
                to->motion2 = entry->motion;
                to->shape2 = entry->shape;
            }
            groups++;
        }
    }
    gBattleParams->groupCount = groups;
    gBattleParams->commonTextures = FldTreasureModelFindById(1)->textures;
    for (i = 0; i < 70; i++) {
        PoolModel *common = FldTreasureModelFindById(i);

        if (common == 0) {
            gBattleParams->commonTrees[i] = 0;
        } else {
            gBattleParams->commonTrees[i] = common->tree;
        }
    }

    gBattleParams->faceTextures = &msgFaceTexList;
    gBattleParams->menuTextures = &gMenuTexList;
    gBattleParams->tables[0] = gMemberStartTable;
    gBattleParams->tables[1] = gMembers;
    gBattleParams->tables[2] = gMemberLevelTable;
    gBattleParams->tables[3] = gItemTable;
    gBattleParams->tables[4] = gSkillBookTable;
    gBattleParams->tables[5] = gSetSkillBookTable;
    gBattleParams->tables[6] = gSkillTable;
    gBattleParams->tables[7] = gMemberSkillTable;
    gBattleParams->tables[8] = gSetSkillTable;
    gBattleParams->save = gSaveData;
    gBattleParams->sky = FldSkyParamsGet();
    gBattleParams->font = gFontGlyphData;
    {
        s32 *from = MapConfigGet()->battle;

        for (i = 0; i < 3; i++) {
            gBattleParams->mapBattle[i] = from[i];
        }
    }
    gBattleParams->fontMargins = gFontGlyphMargins;
}

void FieldBattleStart(TenantChr *enemy) {
    FieldSetState(3);
    FieldBattleParamsFill(enemy);
    gBattleEncounter = enemy;
}

static inline void ClearTo(s32 *word, s32 *end) {
    while (word < end) {
        *word++ = 0;
    }
}

/* reads a whole file to 0x108000 and clears the rest of the area.
 * matching quirk: declared to return a value though it has none: the registers
 * of its caller, FieldStateBattle, only match then. */
s32 FieldBattleProgramLoad(void) {
    s32 file = FieldGdFsOpen(gBattleProgramFileName, gFieldProgramDir);

    gBattleProgramFile = file;
    if (file != 0) {
        s32 *word;

        gdFsGetFileSize(file, &gBattleProgramSize);
        (*(void (**)(s32, s32 *)) gdFsGetFileSctSizeSlot)(gBattleProgramFile, &gBattleProgramSectors);
        gdFsReqRd32(gBattleProgramFile, gBattleProgramSectors, 0x108000);
        ClearTo((s32 *) ((gBattleProgramSectors << 11) + 0x108000), (s32 *) 0x178000);
    }
}

/* runs the battle overlay, loaded at 0x108000 */
void FieldBattleRun(void) {
    (*(void (*)(s32, BattleParams *)) 0x108000)(1, gBattleParams);
}

void FieldBattleLoadTick(void) {
    s32 step = gBattleLoadStep;

    if (step == 0) {
        s32 state = gdFsGetStat(gBattleProgramFile);

        if (state == 1) {
            gBattleLoadStep = state;
            gdFsClose(gBattleProgramFile);
        } else if (state != 2) {
            gdFsReqRd32(gBattleProgramFile, gBattleProgramSectors, 0x108000);
        }
    } else if (step == 1) {
        s32 file = gBattleParams->formation;

        gBattleDataRead = FieldReadStart(7, file ? file : step, FieldHeapAlloc);
        gBattleLoadStep++;
    } else if (step == 2) {
        if (FieldReadState(gBattleDataRead) == 2) {
            s32 sectors = FieldReadSectors(gBattleDataRead);
            void *data = FieldReadData(gBattleDataRead);

            (*(void (**)(s32, void *, u32))njMemCopySQSlot)(gBattleBuffer, data, (u32)(sectors << 11) >> 5);
            FieldHeapFree(data);
            FieldReadFree(gBattleDataRead);
            gBattleLoadStep++;
        }
    }
}

/* state 3: a battle, from the fade out of the field to the fade back in */
void FieldStateBattle(void) {
    s32 i;

    switch (gFieldBattleStep) {
    case 0:
        SndSaveAmbientAndStop();
        SndSetVolume(SndGetStreamHandle(), 0, 10);
        gBattleLoadStep = 0;
        ScriptFlagsSet(0x1A, 7, 1);
        FieldBattleProgramLoad();
        syMallocStat(&gFieldHeapFreeBeforeBattle, &gFieldHeapLargestBeforeBattle);
        FldBgReset();
        if (++gSaveData->encounters > 9999998) {
            gSaveData->encounters = 9999999;
        }
        MenuFreeTextures(6);
        FieldMapFreeKeptFiles();
        FieldMapCacheFree();
        FieldPartyExtraTexRelease();
        syMallocStat(&gFieldHeapFreeBeforeBattle, &gFieldHeapLargestBeforeBattle);
        gBattleBuffer = (void *)memAlloc(0x200000);
        syMallocStat(&gFieldHeapFreeBeforeBattle, &gFieldHeapLargestBeforeBattle);
        if (gFieldHeapFreeBeforeBattle != gFieldHeapLargestBeforeBattle) {
            FieldBattleStub();
        }
        gFieldBattleStep = 1;
        gFieldBattleCounter = 0;
    case 1:
        if (gFieldBattleCounter == 1 && ScriptFlagTestBit(0x1F, 5, 0) != 0) {
            gFieldBattleStartSound = SndAlloc(0xF);
            SndPlay(gFieldBattleStartSound, 0xF);
        }
        if (FieldBattleTransitionTick() != 0) {
            /* matching quirk: the do/while */
            do {
                gFieldBattleCounter = 0;
                gFieldBattleStep++;
            } while (0);
        }
        FieldBattleLoadTick();
        gFieldBattleFadeFrames = 30;
        gFieldBattleCounter++;
        break;
    case 2:
        FieldBattleLoadTick();
        if (gFieldBattleFadeFrames == 30) {
            gFieldBattleFadeFrames = 29;
            SndSetVolume(gFieldBattleStartSound, 0, 0xB4);
        }
        if (gBattleLoadStep != 3) {
            break;
        }
        if (--gFieldBattleFadeFrames > 0) {
            break;
        }
        SndFree(SndGetStreamHandle());
        gChrTenantIconShown = 0;
        gBattleParams->buffer = gBattleBuffer;
        gBattleLoadStep = 0;
        gFieldBattleCounter = 0;
        gFieldBattleStep++;
    case 3:
        TexEntriesPin();
        FieldTexListInit();
        syMallocStat(&gFieldHeapFreeAfterBattle, &gFieldHeapLargestAfterBattle);
        {
            s32 changed = 0;

            if (gFieldHeapFreeAfterBattle != gFieldHeapFreeBeforeBattle) {
                changed++;
            }
            if (gFieldHeapLargestAfterBattle != gFieldHeapLargestBeforeBattle) {
                changed++;
            }
            if (changed != 0) {
                FieldBattleStub();
            }
        }
        njSetVSyncFunction(0);
        FieldBattleRun();
        CamMatrixStackInit();
        SndLoadGroupBank(gSndGroupBankId);
        TexEntriesUnpin();
        FieldVSyncInstall();
        gBattleBuffer = 0;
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
            FldMoveCmdHoldMember(0, 0x3C);
            FldMoveCmdHoldMember(1, 0x3C);
            FldMoveCmdHoldMember(2, 0x3C);
            FldMoveCmdHoldMember(3, 0x3C);
            FldMoveCmdFadeLevel(0x1E, 0.0f);
        }
        FogApply();
        ScriptFlagsSet(0x1A, 7, 2);
        gFieldBattleStep++;
        break;
        case 4: {
            s32 survivor;
            s32 count;
            TenantRecord *record;

            i = 0;
            (*(void (**)(s32, s32)) func_002510C0_4Slot)(0xF, 6);
            SndResumeAmbient();
            FieldTexListInit();
            MenuTextReset();
            MenuLoadFaceTextures(0);
            gdFsSetDir(gFieldMapDir);
            survivor = 0;
            record = gBattleEncounter->record;
            gFieldBattleCounter = 0;
            for (; i < gBattleParams->groupCount; i++) {
                if (record->parts[i].model != 0 && (count = gBattleParams->groups[i].count) > 0) {
                    survivor = (s32)record->parts[i].model;
                    break;
                }
            }
            if (survivor == 0) {
                gBattleEncounter->flags &= ~TENANT_SHOWN;
            } else {
                gBattleEncounter->model = (ChrModel *)survivor;
            }
            for (i = 0; i < gBattleParams->groupCount; i++) {
                if (record->parts[i].model != 0) {
                    count = gBattleParams->groups[i].count;

                    record->parts[i].curType = count;
                    gFieldBattleCounter += count;

                }
            }
            if (gFieldBattleCounter == 0) {
                gBattleEncounter->flags &= ~(TENANT_SHOWN | TENANT_ACTIVE);
                /* matching quirk: the do/while */
                do {
                    s16 id = record->flagId;
                    u16 flag = record->flagId;
                    if (id != 0) {
                        if (id <= 1000) {
                            EvtScnrFlagSet((u16)(flag + 0xF80), 1);
                        } else {
                            EvtScnrFlagSet((u16)(flag + 0x618), 1);
                        }
                    }
                } while (0);
            } else {
                /* enemies are left: the party ran */
                if (++gSaveData->escapes > 9999998) {
                    gSaveData->escapes = 9999999;
                }
            }
            gFieldBattleStep++;
        }
    case 5:
        if (FieldMapKeptFilesLoad() == 0) {
            break;
        }
        gFieldBattleStep++;
    case 6:
        if (FldBgReadFile() == 0) {
            break;
        }
        gFieldBattleStep++;
    case 7:
        FieldPartyExtraTexReload();
        gFieldBattleStep++;
    case 8:
        if (SndAmbientTick() != 0) {
            gFieldBattleStep = 0;
            ScriptFlagsSet(0x1A, 7, 0);
            FieldSetState(2);
        }
        break;
    }
}

/* loads a program to 0x108000, runs it with the battle's parameters and goes
   to the title program when its answer says so */
s32 FieldRunProgram(s32 which) {
    u32 (*program)(s32, BattleParams *) = (u32 (*)(s32, BattleParams *)) 0x108000;
    s32 info[2];
    s32 file = FieldGdFsOpen(gFieldRunProgramFileName, gFieldProgramDir);
    u32 result;

    if (file != 0) {
        gdFsGetFileSize(file, &info[0]);
        gdFsGetFileSctSize(file, &info[1]);
        FieldGdFsRead(file, info[1], (void *) 0x108000);
        gdFsClose(file);
        ClearTo((s32 *) ((info[1] << 11) + (s32) program), (s32 *) 0x178000);
        FlushCache(0);
        FlushCache(2);
        result = program(which | 0x8000, gBattleParams);
        FieldVSyncInstall();
        switch ((result >> 16) & 0xFFF) {
        case 0:
            break;
        case 1:
        case 2:
            gFieldExit = 1;
            gFieldNextProgram = 3;
            break;
        }
    }
}

void FieldCallProgram(s32 which) {
    MenuFreeTextures(0x10);
    FieldRunProgram(which);
    MenuSetupStatusLabels();
}

/* The effect between the field and a battle, chosen by
   gFieldBattleTransitionKind: a camera script (0, 1), the sun swinging round
   (2) or light 1 flaring (3) while the screen fades, or else the zoom of
   field_transition.c. 1 when it has finished. */
s32 FieldBattleTransitionTick(void) {
    Vec offset;
    Vec angle;
    FieldLight *light;

    if (gFieldBattleTransitionKind < 4) {
        FieldDraw();
        switch (gFieldBattleTransitionKind) {
        case 0:
            gBattleTransitionCamScript = CamScrExec(gBattleTransitionCamScript, &camField, 0);
            if (gFieldBattleTransitionFrame == 15) {
                FadeSet(0, 0.0f);
                FldMoveCmdFadeLevel(30, 1.0f);
            }
            gFieldBattleTransitionFrame++;
            if (gBattleTransitionCamScript == 0) {
                gFieldBattleTransitionFrame = 0;
                gBattleTransitionCamScript = 0x10;
                return 1;
            }
            break;
        case 1:
            gBattleTransitionCamScriptAlt = CamScrExec(gBattleTransitionCamScriptAlt, &camField, 0);
            if (gFieldBattleTransitionFrame == 15) {
                FadeSet(0, 0.0f);
                FldMoveCmdFadeLevel(30, 1.0f);
            }
            gFieldBattleTransitionFrame++;
            if (gBattleTransitionCamScriptAlt == 0) {
                gFieldBattleTransitionFrame = 0;
                gBattleTransitionCamScriptAlt = 0x11;
                return 1;
            }
            break;
        case 2:
            light = FldPointLightFindById(2);
            offset.x = -light->direction[0];
            offset.y = -light->direction[1];
            offset.z = -light->direction[2];
            OccRotToVecStub(&offset, &angle);
            if (gFieldBattleTransitionFrame == 0) {
                gBattleTransitionSavedAngle[0] = angle.x;
                gBattleTransitionSavedAngle[1] = angle.y;
                gBattleTransitionSavedIntensity = light->intensity[0];
            }
            light->intensity[0] += 0.07f;
            angle.y += gFieldBattleTransitionFrame * 3;
            OccVecToRotStub(&angle, &offset);
            light->direction[0] = offset.x;
            light->direction[1] = offset.y;
            light->direction[2] = offset.z;
            if (gFieldBattleTransitionFrame == 15) {
                FadeSet(0xFFFFFF, 0.0f);
                FldMoveCmdFadeLevel(30, 1.0f);
            }
            if (gFieldBattleTransitionFrame == 45) {
                FldMoveCmdFadeColor(0, 15);
            }
            gFieldBattleTransitionFrame++;
            if (gFieldBattleTransitionFrame > 60) {
                OccVecToRotStub((Vec *) gBattleTransitionSavedAngle, &offset);
                light->direction[0] = offset.x;
                gFieldBattleTransitionFrame = 0;
                light->direction[1] = offset.y;
                light->direction[2] = offset.z;
                light->intensity[0] = gBattleTransitionSavedIntensity;
                return 1;
            }
            break;
        case 3:
            light = FldPointLightFindById(1);
            if (gFieldBattleTransitionFrame == 0) {
                gBattleTransitionSavedIntensityAlt = light->intensity[0];
            }
            light->intensity[0] += 0.08f;
            if (gFieldBattleTransitionFrame == 15) {
                FadeSet(0xFFFFFF, 0.0f);
                FldMoveCmdFadeLevel(30, 1.0f);
            }
            if (gFieldBattleTransitionFrame == 45) {
                FldMoveCmdFadeColor(0, 15);
            }
            gFieldBattleTransitionFrame++;
            if (gFieldBattleTransitionFrame > 60) {
                gFieldBattleTransitionFrame = 0;
                light->intensity[0] = gBattleTransitionSavedIntensityAlt;
                return 1;
            }
            break;
        }
    } else {
        if (gFieldBattleTransitionFrame == 0) {
            gsZoomTransitionStart();
            gFieldDrawSuppressed = 1;
            gFieldBattleTransitionFrame++;
            return 0;
        }
        gFieldBattleTransitionFrame++;
        if (gFieldBattleTransitionFrame != 15) {
            if (gFieldBattleTransitionFrame > 30) {
                gFieldBattleTransitionFrame = 0;
                gFieldDrawSuppressed = 0;
                return 1;
            }
        } else {
            FadeSet(0, 0.0f);
            FldMoveCmdFadeLevel(15, 1.0f);
        }
    }
    return 0;
}
