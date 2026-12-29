/* Handing over to a battle: its parameters, loading the battle program and running it. */
#include "common.h"
#include "slots.h"
#include "field_read.h"
#include "field_heap.h"

typedef struct {
    s32 pad0;
    u8 *model;
    u8 *motion;
} Model;

typedef struct {
    u8 unk0[0x3C];
    Model *info;
} Body;

typedef struct {
    u8 unk0[0x2];
    s16 id;
    u8 unk4[0x20];
    Body *body;
} Actor;

typedef struct {
    s32 id;
    void *model;
    const u8 *motion;
} BattleMember;

typedef struct {
    s32 id;
    s32 count;
    void *model;
    void *motion;
    void *extra1Model;
    void *extra1Motion;
    void *extra2Model;
    void *extra2Motion;
} BattleGroup;

/* what the field hands the battle overlay: FieldBattleParamsFill fills it */
typedef struct {
    s32 memberCount;
    BattleMember members[4];
    s32 groupCount;
    BattleGroup groups[4];
    s32 unkB8;
    s32 sounds[0x46];
    void *unk1D4;
    void *unk1D8;
    s32 unk1DC;
    s32 result;
    s32 data[9];
    void *save;
    s32 unk20C;
    s32 unk210;
    s32 unk214[3];
    void *files;
    s32 unk224;
} BattleParams;

/* one of the four kinds of monster an encounter brings */
typedef struct {
    s16 id;
    u8 unk2[0x2];
    u8 count;
    u8 unk5[0x3];
    Body *body;
    u8 unkC[0x4];
} MonsterEntry;

typedef struct {
    s16 id;
    u8 unk2[0x6];
    s16 flag;
    u8 unkA[0xA];
    MonsterEntry entries[4];
} MonsterGroup;

/* the field's record of the monsters that were met */
typedef struct {
    u8 unk0[0x8];
    u16 flags;
    u8 unkA[0x2];
    s32 enemy;
    u8 unk10[0x3C];
    MonsterGroup *group;
} Encounter;

typedef struct {
    u8 unk0[0x10];
    s32 battles;
    s32 wins;
} SaveData;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct {
    u8 unk0[0x10];
    Vec position;
    u8 unk1C[0x20];
    f32 zoom;
} Camera;

/* the name orders the registers of FieldStateBattle */
extern void *gBattleBuffer;
extern s32 EvtScnrFlagGet(s32);
extern Actor *PartyMemberGet(s32);
extern u8 *FldCamConfigGet(void);
extern Model *FldTreasureModelFindById(s32);
extern Model *ChrModelFindMotion(Body *, s32);
extern s32 FldSkyParamsGet(void);
extern BattleParams *gBattleParams;
extern s32 gFontGlyphData;
extern s32 gFontGlyphMargins;
extern u8 msgFaceTexList[];
extern u8 gMenuTexList[];
extern SaveData *gSaveData;
extern s32 gMemberStartTable;
extern s32 gMembers;
extern s32 gMemberLevelTable;
extern s32 gItemTable;
extern s32 gSkillBookTable;
extern s32 gSetSkillBookTable;
extern s32 gSkillTable;
extern s32 gMemberSkillTable;
extern s32 gSetSkillTable;
extern void FieldSetState(s32);
extern Encounter *gBattleEncounter;
extern char gBattleProgramFileName[];
extern s32 gFieldProgramDir;
extern s32 gBattleProgramFile;
extern s32 gBattleProgramSize;
extern s32 gBattleProgramSectors;
extern s32 FieldGdFsOpen(char *, s32);
extern s32 gBattleLoadStep;
extern s32 gBattleDataRead;
extern u8 FieldReadStart(s32 partition, s32 file, void *(*alloc)(s32));
extern s32 FieldReadState(s32 id);
extern s32 FieldReadSectors(s32 id);
extern void *FieldReadData(s32 id);
extern s32 FieldReadFree(s32 id);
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
extern void FldMoveCmdGlobalAdd12(s32, f32);
extern void FldMoveCmdGlobalAdd22(s32, s32);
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
extern void FldMoveCmdGlobalAdd11(s32, s32);
extern void FieldDraw(void);
extern s32 CamScrExec(s32, u8 *, s32);
extern Camera *FldPointLightFindById(s32);
extern void FadeSet(u32, f32);
extern s32 gFieldBattleTransitionKind;
extern s32 gFieldDrawSuppressed;
extern s32 gFieldBattleTransitionFrame;
extern s32 gBattleTransitionCamScript;
extern s32 gBattleTransitionCamScriptAlt;
extern u8 camField[];
extern f32 gBattleTransitionSavedAngle[2];
extern f32 gBattleTransitionSavedColor;
extern f32 gBattleTransitionSavedColorAlt;

s32 FieldBattleTransitionTick(void);

void FieldBattleParamsFree(void) {
    if (gBattleBuffer != 0) {
        (*(s32 (**)(s32))memFreeSlot)(gBattleBuffer);
    }
}

void FieldBattleStub(void) {
}

/* fills the block the battle overlay is given */
void FieldBattleParamsFill(Encounter *encounter) {
    MonsterGroup *group;
    MonsterEntry *entry;
    s32 groups;
    s32 count;
    s32 i;

    count = 0;
    gBattleParams->memberCount = 4;
    for (i = 0; i < 4; i++) {
        Actor *actor = PartyMemberGet(i);

        if (actor != 0 && EvtScnrFlagGet((u16)(actor->id + 0x84F)) == 0) {
            gBattleParams->members[count].id = actor->id;
            gBattleParams->members[count].model = actor->body->info->model;
            gBattleParams->members[count].motion = actor->body->info->motion;
            count++;
        }
    }
    gBattleParams->memberCount = count;
    group = encounter->group;
    gBattleParams->unk1DC = group->id;
    gBattleParams->groupCount = 4;
    groups = 0;
    for (i = 0, entry = group->entries; i < 4; i++, entry++) {
        Body *body = entry->body;
        Model *part;
        BattleGroup *to;

        if (body != 0) {
            to = &gBattleParams->groups[i];
            to->id = entry->id;
            to->count = entry->count;
            to->model = body->info->model;
            to->motion = body->info->motion;
            part = ChrModelFindMotion(body, 1);
            to->extra1Model = part->model;
            to->extra1Motion = part->motion;
            part = ChrModelFindMotion(body, 2);
            to->extra2Model = 0;
            to->extra2Motion = 0;
            if (part != 0 || (part = ChrModelFindMotion(body, 3)) != 0) {
                to->extra2Model = part->model;
                to->extra2Motion = part->motion;
            }
            groups++;
        }
    }
    gBattleParams->groupCount = groups;
    gBattleParams->unkB8 = FldTreasureModelFindById(1)->motion;
    for (i = 0; i < 0x46; i++) {
        Model *sound = FldTreasureModelFindById(i);

        if (sound == 0) {
            gBattleParams->sounds[i] = 0;
        } else {
            gBattleParams->sounds[i] = sound->model;
        }
    }

    gBattleParams->unk1D4 = msgFaceTexList;
    gBattleParams->unk1D8 = gMenuTexList;
    gBattleParams->data[0] = gMemberStartTable;
    gBattleParams->data[1] = gMembers;
    gBattleParams->data[2] = gMemberLevelTable;
    gBattleParams->data[3] = gItemTable;
    gBattleParams->data[4] = gSkillBookTable;
    gBattleParams->data[5] = gSetSkillBookTable;
    gBattleParams->data[6] = gSkillTable;
    gBattleParams->data[7] = gMemberSkillTable;
    gBattleParams->data[8] = gSetSkillTable;
    gBattleParams->save = gSaveData;
    gBattleParams->unk20C = FldSkyParamsGet();
    gBattleParams->unk210 = gFontGlyphData;
    {
        s32 *from = (s32 *) (FldCamConfigGet() + 0x34);

        for (i = 0; i < 3; i++) {
            gBattleParams->unk214[i] = from[i];
        }
    }
    gBattleParams->unk224 = gFontGlyphMargins;
}

void FieldBattleStart(s32 arg0) {
    FieldSetState(3);
    FieldBattleParamsFill(arg0);
    gBattleEncounter = arg0;
}

static inline void ClearTo(s32 *word, s32 *end) {
    while (word < end) {
        *word++ = 0;
    }
}

/* reads a whole file to 0x108000 and clears the rest of the area; declared to return a value, which its caller's registers show */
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
        s32 file = gBattleParams->unk1DC;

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
        if (++gSaveData->battles > 9999998) {
            gSaveData->battles = 9999999;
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
        gBattleParams->files = gBattleBuffer;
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
            FldMoveCmdGlobalAdd22(0, 0x3C);
            FldMoveCmdGlobalAdd22(1, 0x3C);
            FldMoveCmdGlobalAdd22(2, 0x3C);
            FldMoveCmdGlobalAdd22(3, 0x3C);
            FldMoveCmdGlobalAdd12(0x1E, 0.0f);
        }
        FogApply();
        ScriptFlagsSet(0x1A, 7, 2);
        gFieldBattleStep++;
        break;
        case 4: {
            s32 enemy;
            s32 count;
            MonsterGroup *group;

            i = 0;
            (*(void (**)(s32, s32)) func_002510C0_4Slot)(0xF, 6);
            SndResumeAmbient();
            FieldTexListInit();
            MenuTextReset();
            MenuLoadFaceTextures(0);
            gdFsSetDir(gFieldMapDir);
            enemy = 0;
            group = gBattleEncounter->group;
            gFieldBattleCounter = 0;
            for (; i < gBattleParams->groupCount; i++) {
                if (group->entries[i].body != 0 && (count = gBattleParams->groups[i].count) > 0) {
                    enemy = (s32)group->entries[i].body;
                    break;
                }
            }
            if (enemy == 0) {
                gBattleEncounter->flags &= ~1;
            } else {
                gBattleEncounter->enemy = enemy;
            }
            for (i = 0; i < gBattleParams->groupCount; i++) {
                if (group->entries[i].body != 0) {
                    count = gBattleParams->groups[i].count;

                    group->entries[i].count = count;
                    gFieldBattleCounter += count;

                }
            }
            if (gFieldBattleCounter == 0) {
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
s32 FieldRunProgram(s32 arg0) {
    u32 (*program)(s32, u8 *) = (u32 (*)(s32, u8 *)) 0x108000;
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
        result = program(arg0 | 0x8000, gBattleParams);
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

void FieldCallProgram(s32 arg0) {
    MenuFreeTextures(0x10);
    FieldRunProgram(arg0);
    MenuSetupStatusLabels();
}

/* the effect between the field and a battle, one of five chosen by
   gFieldBattleTransitionKind; 1 when it has finished */
s32 FieldBattleTransitionTick(void) {
    Vec offset;
    Vec angle;
    Camera *camera;

    if (gFieldBattleTransitionKind < 4) {
        FieldDraw();
        switch (gFieldBattleTransitionKind) {
        case 0:
            gBattleTransitionCamScript = CamScrExec(gBattleTransitionCamScript, camField, 0);
            if (gFieldBattleTransitionFrame == 15) {
                FadeSet(0, 0.0f);
                FldMoveCmdGlobalAdd12(30, 1.0f);
            }
            gFieldBattleTransitionFrame++;
            if (gBattleTransitionCamScript == 0) {
                gFieldBattleTransitionFrame = 0;
                gBattleTransitionCamScript = 0x10;
                return 1;
            }
            break;
        case 1:
            gBattleTransitionCamScriptAlt = CamScrExec(gBattleTransitionCamScriptAlt, camField, 0);
            if (gFieldBattleTransitionFrame == 15) {
                FadeSet(0, 0.0f);
                FldMoveCmdGlobalAdd12(30, 1.0f);
            }
            gFieldBattleTransitionFrame++;
            if (gBattleTransitionCamScriptAlt == 0) {
                gFieldBattleTransitionFrame = 0;
                gBattleTransitionCamScriptAlt = 0x11;
                return 1;
            }
            break;
        case 2:
            camera = FldPointLightFindById(2);
            offset.x = -camera->position.x;
            offset.y = -camera->position.y;
            offset.z = -camera->position.z;
            OccRotToVecStub(&offset, &angle);
            if (gFieldBattleTransitionFrame == 0) {
                gBattleTransitionSavedAngle[0] = angle.x;
                gBattleTransitionSavedAngle[1] = angle.y;
                gBattleTransitionSavedColor = camera->zoom;
            }
            camera->zoom += 0.07f;
            angle.y += gFieldBattleTransitionFrame * 3;
            OccVecToRotStub(&angle, &offset);
            camera->position.x = offset.x;
            camera->position.y = offset.y;
            camera->position.z = offset.z;
            if (gFieldBattleTransitionFrame == 15) {
                FadeSet(0xFFFFFF, 0.0f);
                FldMoveCmdGlobalAdd12(30, 1.0f);
            }
            if (gFieldBattleTransitionFrame == 45) {
                FldMoveCmdGlobalAdd11(0, 15);
            }
            gFieldBattleTransitionFrame++;
            if (gFieldBattleTransitionFrame > 60) {
                OccVecToRotStub((Vec *) gBattleTransitionSavedAngle, &offset);
                camera->position.x = offset.x;
                gFieldBattleTransitionFrame = 0;
                camera->position.y = offset.y;
                camera->position.z = offset.z;
                camera->zoom = gBattleTransitionSavedColor;
                return 1;
            }
            break;
        case 3:
            camera = FldPointLightFindById(1);
            if (gFieldBattleTransitionFrame == 0) {
                gBattleTransitionSavedColorAlt = camera->zoom;
            }
            camera->zoom += 0.08f;
            if (gFieldBattleTransitionFrame == 15) {
                FadeSet(0xFFFFFF, 0.0f);
                FldMoveCmdGlobalAdd12(30, 1.0f);
            }
            if (gFieldBattleTransitionFrame == 45) {
                FldMoveCmdGlobalAdd11(0, 15);
            }
            gFieldBattleTransitionFrame++;
            if (gFieldBattleTransitionFrame > 60) {
                gFieldBattleTransitionFrame = 0;
                camera->zoom = gBattleTransitionSavedColorAlt;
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
            FldMoveCmdGlobalAdd12(15, 1.0f);
        }
    }
    return 0;
}
