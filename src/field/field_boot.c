/* Starting the field: memory layout, directories, the Ninja library, common files and the boot state. */
#include "common.h"
#include "field_msg.h"
#include "field_vec.h"
#include "slots.h"

/* what the four directory handles keep their entries in */
typedef struct {
    s32 program;
    s32 map;
    s32 data;
    s32 menu;
} DirWorkAreas;

typedef struct {
    s32 mode;           /* of njChangeSystem */
    u8 pad4[0x28];
    f32 aspect;         /* njSetAspect's vertical one */
} DisplayState;

/* an archive to open as an AFS partition; partition 0 ends the list */
typedef struct {
    s8 partition;
    char *name;
    u16 files;
} AfsPartition;

/* Shinobi's SYS_RTC_DATE */
typedef struct {
    u16 year;
    u8 month;
    u8 day;
    u8 hour;
    u8 minute;
    u8 second;
    u8 dayOfWeek;
    u8 ageOfMoon;
} RtcDate;

extern s32 FieldVSyncHandler;
extern DirWorkAreas gFieldDirWorkAreas;
extern s32 gFieldMemBlock;
extern s32 gFieldMemLeft;
extern s32 gFieldBufferBlock;
extern s32 gCamMatrixStack;
extern s32 gFieldTextureBuffer;
extern u8 *gFieldWorkBuffer;
extern u8 *gFieldNodeShapeBuffer;
extern s32 FieldHeapAlloc(s32);
extern s32 FrameListsInit(s32);
extern s32 MapWallInit(s32);
extern s32 MapPolyGridMemInit(s32);
extern s32 MapPathInit(s32);
extern void FldTreasureAlloc(void);
extern void FldMoveCmdPoolInit(void);
extern s32 FieldBattleParamsAlloc(void);
extern s32 FieldArenaInit(s32);
extern s32 FieldScratchInit(s32);
extern void FieldReadInit(void);
extern void FieldStaticArenaInit(void);
extern s32 FieldStaticAlloc32(s32);
extern void FieldPartyModelsMemInit(void);
extern s32 FldObjInit(s32);
extern void FldTreasureModelInit(void);
extern s32 PartTexAlloc(s32);
extern s32 FldBgMemInit(s32);
extern void FieldSoftReset();
extern s32 FieldSoftResetRequested();
extern void FieldGdFsChangeDirRetry(char *);
extern s32 gFieldProgramDir;
extern s32 gFieldDataDir;
extern s32 gFieldMapDir;
extern s32 gFieldMenuDir;
extern s32 gFieldRootDirName;
extern s32 gFieldProgramDirName;
extern s32 gFieldMapDirName;
extern s32 gFieldDataDirName;
extern s32 gFieldMenuDirName;
extern DisplayState gFieldDisplay;
extern s8 gDebugDisplayFrameCount;
extern s32 gFieldNjFrameMode;
extern s32 gFieldHeapFreeAtStart;
extern s32 gFieldHeapBlockAtStart;
extern s32 gLibVersion;
extern u8 D_00239802;
extern s32 gFldDrawModelFuncPtr;
extern s32 gFieldModelDrawFuncs;
extern AfsPartition gFieldAfsPartitions[];
extern char gFieldAfsDirName[];
extern void FieldAfsLoadPartitionRetry(s32, char *, char *, u16);
extern char gFieldCommonTexFileName[];
extern s32 FieldGdFsOpen(char *, s32);
extern s32 FieldGdFsRead(s32, s32, void *);
extern s32 TexEntryLoad(void *);
extern void FieldSetState(s32);
extern void TexSystemInit(s32);
extern s32 D_00239370;
extern s8 gDebugPrintSize;
extern s32 FieldMapRequest(s32, s32);
extern void ScriptVarsBind(void);
extern void SndInit(void);
extern s32 TextInit(void);
extern void FieldCompassSpritesInit(void);
extern void MsgTileGridInit(void);
extern s32 MenuLoadResourcesStep(void);
extern s32 FieldStartupPartySetup(void);
extern void FieldMapListRead(void);
extern void McInit(void);
extern s32 FieldIniStartMapGet(void);
extern s32 FieldIniStartPointGet(void);
extern void FieldIniApply(void);
extern void ScriptFlagsSet(s32, s32, s32);
extern s32 FieldPartyLoad(void);
extern void FieldPartyArrange(void);
extern s32 FldTreasureLoadStep(void);
extern void CamFieldInit(void);
extern void FldPointLightInit(void);
extern void FieldModelDrawFuncsInit(void);
extern void FogInit(void);
extern void TexDefaultSetMark(s32);
extern u16 *gSaveMapNumber;
extern u32 gFieldBootStep;
extern s32 gFieldProgramArg;
extern s32 gFieldStartDate[];
extern void SndStopAll(void);
extern void FieldFatalError(s32);
extern void FieldBattleParamsFree(void);
extern void McSyncWait(void);
extern void FieldHeapFreeAll(void);

s32 MainTypeSize(s16 *type) {
    s16 t = *type;

    if (t == 0x29) {
        return 0x18;
    }
    if (t == 0x2A) {
        return 0x1C;
    }
    return 0x18;
}

/* for directions: w is 0 */
void VecAddDirMain(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 0;
}

void VecSubDirMain(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 0;
}

void VecScaleDirMain(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyDirMain(f32 *r, f32 *a) {
    *r++ = *a++;
    *r++ = a[0];
    r[0] = a[1];
    r[1] = 0;
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterDirMain(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeDirMain(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

/* for points: w is 1 */
void VecAddPointMain(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    *r++ = a[0] + b[0];
    r[0] = a[1] + b[1];
    r[1] = 1.0f;
}

void VecSubPointMain(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    *r++ = a[0] - b[0];
    r[0] = a[1] - b[1];
    r[1] = 1.0f;
}

/* x = -w, w = x cut to a whole number */
void VecSwapXWMain(f32 *v) {
    f32 x = v[0];

    v[0] = -v[3];
    v[3] = (s32)x;
}

void VecScaleMain(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecMidMain(f32 *r, f32 *a, f32 *b) {
    *r++ = (*a++ + *b++) * 0.5f;
    r[0] = (a[0] + b[0]) * 0.5f;
    r[1] = (a[1] + b[1]) * 0.5f;
}

void VecAddMain(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ + *b++;
    r[0] = a[0] + b[0];
    r[1] = a[1] + b[1];
}

void VecSubMain(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ - *b++;
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
}

void VecMulMain(f32 *r, f32 *a, f32 *b) {
    *r++ = *a++ * *b++;
    r[0] = a[0] * b[0];
    r[1] = a[1] * b[1];
}

void VecScale3Main(f32 *v, f32 s) {
    *v++ *= s;
    *v++ *= s;
    *v *= s;
}

void VecCopyMain(f32 *r, f32 *a) {
    *r++ = *a++;
    r[0] = a[0];
    r[1] = a[1];
}

/* Turns the vector a quarter turn in the ground plane. */
void VecRotateQuarterMain(f32 *v) {
    f32 x = -v[2];

    v[2] = v[0];
    v[0] = x;
}

void VecNormalizeMain(f32 *v) {
    f32 scale = InvSqrt(VuVecDot(v, v));

    v[0] *= scale;
    v[1] *= scale;
    v[2] *= scale;
}

void VecCrossMain(f32 *r, f32 *a, f32 *b) {
    r += 2;
    *r-- = a[0] * b[1] - a[1] * b[0];
    *r-- = a[2] * b[0] - a[0] * b[2];
    *r = a[1] * b[2] - a[2] * b[1];
}

f32 VecDotMain(f32 *a, f32 *b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisMain(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = InvSqrt(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    sqrtf(lengthSq);
    angle = acosf(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

void FieldVSyncInstall(void) {
    (*(s32 (**)(s32 *))njSetVSyncFunctionSlot)(&FieldVSyncHandler);
}

/* lays out the field's memory: each subsystem takes its share of one arena */
void FieldMemLayoutInit(void) {
    s32 next;

    FieldStaticArenaInit();
    next = FieldStaticAlloc32(0x5550);
    gFieldDirWorkAreas.program = next;
    gFieldDirWorkAreas.map = next + 0x2D0;
    gFieldDirWorkAreas.data = next + 0x4790;
    gFieldDirWorkAreas.menu = next + 0x5290;
    next = FieldHeapAlloc(0x3800);
    gFieldBufferBlock = next;
    gCamMatrixStack = next;
    gFieldTextureBuffer = next + 0x1000;
    gFieldNodeShapeBuffer = next + 0x2000;
    FieldPartyModelsMemInit();
    FldTreasureModelInit();
    FldMoveCmdPoolInit();
    next = FieldHeapAlloc(0x380000);
    gFieldMemBlock = next;
    next = FieldScratchInit(next);
    FieldReadInit();
    next = MapPathInit(next);
    next = FldBgMemInit(next);
    next = MapWallInit(next);
    next = FrameListsInit(next);
    next = MapPolyGridMemInit(next);
    next = FldObjInit(next);
    next = FieldArenaInit(next);
    next = PartTexAlloc(next);
    FldTreasureAlloc();
    FieldBattleParamsAlloc();
    next = (next & 0x1F) ? (next & 0xFFFFFFE0) + 0x20 : next;
    gFieldWorkBuffer = next;
    next += 0x40000;
    gFieldMemLeft = 0x380000 - (next - gFieldMemBlock);
}

void FieldGdFsLoadDirRetry(s32 name, s32 dir) {
    while (1) {
        if ((*(s32 (**)(s32, s32))gdFsLoadDirSlot)(name, dir) == 0) {
            return;
        }
        if (FieldSoftResetRequested() == 1) {
            FieldSoftReset();
        }
    }
}

void FieldGdFsDirsLoad(void) {
    gFieldProgramDir = gdFsCreateDirhn(gFieldDirWorkAreas.program, 0x10);
    gFieldMapDir = gdFsCreateDirhn(gFieldDirWorkAreas.map, 0x190);
    gFieldDataDir = gdFsCreateDirhn(gFieldDirWorkAreas.data, 0x40);
    gFieldMenuDir = gdFsCreateDirhn(gFieldDirWorkAreas.menu, 0x10);
    FieldGdFsChangeDirRetry((char *)&gFieldRootDirName);
    FieldGdFsLoadDirRetry(&gFieldProgramDirName, gFieldProgramDir);
    FieldGdFsLoadDirRetry(&gFieldMapDirName, gFieldMapDir);
    FieldGdFsLoadDirRetry(&gFieldDataDirName, gFieldDataDir);
    FieldGdFsLoadDirRetry(&gFieldMenuDirName, gFieldMenuDir);
}

/* Sets the screen up for the video mode in use. */
void FieldNinjaInit(void) {
    s32 mode;
    f32 scale;

    switch (syCblCheckBroadcast()) {
    case 1:
        scale = 1.0f;
        mode = 1;
        break;
    case 0:
        scale = 0.91f;
        mode = 0x38;
        break;
    case 2:
        scale = 1.09f;
        mode = 0x3A;
        break;
    }
    gLibVersion = (*(u32 (**)(void))njVersionSlot)();
    gFieldDisplay.mode = mode;
    gFieldDisplay.aspect = scale;
    gDebugDisplayFrameCount = 1;
    (*(void (**)(s32))func_0025D260Slot)(0x120000);
    njChangeSystem(mode, gFieldNjFrameMode, gDebugDisplayFrameCount);
    (*(void (**)(s32, s32))func_002510C0_4Slot)(0xF, 6);
    njSetAspect(1.0f, scale);
    njInitVertexBuffer(0xFFFA0000, 0x10000, 0x2C000, 0x10000, 0x4000);
    syMallocStat(&gFieldHeapFreeAtStart, &gFieldHeapBlockAtStart);
    FieldMemLayoutInit();
    njInitMatrix(gCamMatrixStack, 0x40, 1);
    gFieldBufferBlock = (s32)gFieldWorkBuffer;
    (*(void (**)(u8 *, s32))njInit3DSlot)(gFieldWorkBuffer, 0x800);
    gFieldNodeShapeBuffer = gFieldWorkBuffer + 0x21000;
    (*(void (**)(u8 *))njCnkSetMorphVerticesSlot)(gFieldNodeShapeBuffer);
    (*(void (**)(s32))njPolygonCullingSlot)(1);
    njControl3D(0);
    CamFollowRequest(0xFF);
    njSetBorderColor(0);

}

void FieldDrawInit(void) {
    njControl3D(4);
    njSetConstantAttr(0xFDFFFFFF, 0);
    njSetBackColor(0, 0, 0);
    njSetBorderColor(0);
    D_00239802 = 0;
    gFldDrawModelFuncPtr = gFieldModelDrawFuncs;
}

/* Loads the partition tables of the archives the field uses. */
void FieldAfsPartitionsLoad(void) {
    char *buffer = (char *)FieldStaticAlloc32(0xC18);
    s32 offset = 0;
    s32 kind;
    s32 i;

    FieldGdFsChangeDirRetry(gFieldAfsDirName);
    for (i = 0; (kind = gFieldAfsPartitions[i].partition) != 0; i++) {
        FieldAfsLoadPartitionRetry(kind, gFieldAfsPartitions[i].name, buffer + offset, gFieldAfsPartitions[i].files);
        offset += afsGetPartitionState(kind);
    }
}

/* reads a file whole and hands it to TexEntryLoad */
void FieldCommonTexLoad(void) {
    s32 info[2];
    s32 file = FieldGdFsOpen(gFieldCommonTexFileName, gFieldDataDir);
    void *data;

    gdFsGetFileSize(file, &info[0]);
    gdFsGetFileSctSize(file, &info[1]);
    data = (*(void *(**)(s32)) memAllocSlot)(info[1] << 11);
    while (FieldGdFsRead(file, info[1], data) != 0) {
    }
    gdFsClose(file);
    TexEntryLoad(data);
    memFree(data);
}

/* the field's start: sets everything up and enters state 0 */
void FieldSystemInit(void) {
    RtcDate date;
    s32 seed;

    D_00239370 = 1;
    FieldNinjaInit();
    FieldVSyncInstall();
    (*(void (**)(RtcDate *)) syRtcGetDateSlot)(&date);
    seed = date.year + date.month + date.day + date.hour + date.minute + date.second + date.dayOfWeek +
           date.ageOfMoon;
    (*(void (**)(s32)) func_0029BA28_2Slot)(seed);
    (*(void (**)(s32)) func_0029BA28_2Slot)(seed);
    FieldDrawInit();
    FieldSetState(0);
    TexSystemInit(gFieldTextureBuffer);
    njInitPrint(0, 0, 0);
    njPrintSize(gDebugPrintSize);
    FieldGdFsDirsLoad();
    FieldCommonTexLoad();
}

/* state 0 of the field: starting up, a step a frame, then the first map */
void FieldStateBoot(void) {
    switch (gFieldBootStep) {
    case 0:
        SndInit();
        FieldAfsPartitionsLoad();
        gFieldBootStep++;
        break;
    case 1:
        if (MenuLoadResourcesStep() != 1) {
            break;
        }
        gFieldBootStep++;
    case 2:
        TextInit();
        gFieldBootStep++;
        break;
    case 3:
        FieldIniApply();
        ScriptVarsBind();
        FieldStartupPartySetup();
        gFieldBootStep++;
        break;
    case 4:
        if (FieldPartyLoad() != 1) {
            break;
        }
        gFieldBootStep++;
    case 5:
        if (FldTreasureLoadStep() != 1) {
            break;
        }
        gFieldBootStep++;
    case 6:
        TexDefaultSetMark(0x7000);
        CamFieldInit();
        FldPointLightInit();
        McInit();
        FieldModelDrawFuncsInit();
        FogInit();
        FieldPartyArrange();
        MsgTileGridInit();
        FieldCompassSpritesInit();
        FieldMapListRead();
        ScriptFlagsSet(0x1A, 7, 3);
        gFieldBootStep++;
        break;
    case 7:
        (*(s32 (**)(s32 *)) syRtcGetDateSlot)(gFieldStartDate);
        if (gFieldProgramArg & 0x10) {
            FieldMapRequest(0xD000, 1);
        } else if (gFieldProgramArg & 1) {
            FieldMapRequest(*gSaveMapNumber, -1);
        } else {
            s32 map = FieldIniStartMapGet();

            FieldMapRequest(map, FieldIniStartPointGet());
        }
        gFieldBootStep++;
        break;
    }
}

/* leaving the field: releases what it holds and checks that two counts came
   back to what they were at the start */
void FieldShutdown(void) {
    s32 info[2];

    McSyncWait();
    FieldBattleParamsFree();
    SndStopAll();
    syMallocStat(&info[0], &info[1]);
    FieldHeapFreeAll();
    syMallocStat(&info[0], &info[1]);
    if (info[0] != gFieldHeapFreeAtStart) {
        FieldFatalError(1);
    }
    if (info[1] != gFieldHeapBlockAtStart) {
        FieldFatalError(2);
    }
    vmsLcdUpdateBoot();
    njWaitVSync();
    njSetVSyncFunction(0);
    njStopDisplay();
    func_00258FB8();
    njReleaseTextureAll();
}
