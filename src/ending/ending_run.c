/* The ending program (the staff roll): set up, shut down and the frame. */
#include "common.h"
#include "field_draw.h"
#include "slots.h"
#include "programs.h"

/* the streams and voices held for the program's life */
typedef struct {
    s32 unk0; /* the music */
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Slots;

typedef struct {
    s32 active;
    f32 alpha;
    f32 depth;
    u32 color;
    f32 target;
    f32 step;
} ScreenFade;

/* D_0017FA18: the background's cell, then the line textures in use */
typedef struct {
    u8 unk0[0x24];
    s16 count;
} Roll;

extern s32 gEndingFrames; /* frames */
extern u32 gEndingEmptyLines; /* empty lines since the text ran out */
extern s32 D_0017FA08; /* debug print colour */
extern Roll D_0017FA18;
extern NJS_SPRITE D_0017FA40; /* the background */
extern s32 D_0017FA6C; /* memory and texture memory free at the start */
extern s32 D_0017FA70;
extern s32 D_0017FA74;
extern s32 D_0017FA78;
extern s32 D_0017FA7C;
extern s32 D_0017FA80; /* the same at the end */
extern s32 D_0017FA84;
extern s32 D_0017FA88;
extern s32 D_0017FA8C;
extern s32 D_0017FA90;
extern Slots gEndingSoundHandles;
extern ScreenFade endingFade;
extern void *gEndingTextureBuffer;
extern s32 gEndingIsPal; /* 1: PAL timing */
extern u32 gEndingPad; /* the controller */
extern struct NJS_TEXLIST endingTexList;
extern u8 gEndingTexMemList[];
extern void *gEndingWorkBuffer;
extern s32 gEndingResult;
extern volatile s32 gEndingVsyncCount;
extern s32 gEndingVsyncTotal;
extern s32 gEndingLineNumber;
extern s32 gArchiveDirectory;
extern s32 D_00182864;
extern u8 D_00182F00[];

void func_0017E078(void);
void EndingShutdown(void);
s32 EndingUpdate(void);
void EndingVsyncCallback(void);
void EndingLoadResources(void);
void EndingInitTextTextures(void);
void EndingDrawLines(void);
s32 EndingNextLine(void);
void EndingHeapFree(s32);
s32 EndingGdFsChangeDirRetry(u8 *);
void TextInit(void);
void TextFree(s32);
void SoundInit();
s32 SoundPlayOnce(s32);
void SoundPlay(s32, s32);
void SoundSetVolume(s32, s32, s32);
void SoundStopAll(void);
void SoundUpdateSlots(void);
void SoundManagerFree(void);
void FadeBegin(s32);
void FadeDraw(ScreenFade *);
s32 EndingInitLineQuads();

void EndingInit(void) {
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
            gEndingIsPal = 1; /* PAL */
            mode = 0x3A;
            break;
    }
    njChangeSystem(mode, 0, (s32) scale);
    (*((void (**)(s32, s32)) func_002510C0_4Slot))(0xF, 6);
    njSetBackColor(0, 0, 0);
    njInitVertexBuffer(0x27100, 0, 0x27100, 0, 0);
    syMallocStat(&D_0017FA6C, &D_0017FA70);
    D_0017FA74 = njCalcTexture(0);
    D_0017FA7C = njCalcTexture(2);
    D_0017FA78 = njCalcTexture(1);
    njInitPrint(0, 0, 0);
    (*((void (**)(s32)) njPrintSizeSlot))(0x10);
    (*((void (**)(s32)) njPrintColorSlot))(D_0017FA08);
    gEndingTextureBuffer = (*((s32 *(**)(s32)) memAllocSlot))(0x5000);
    njInitTextureBuffer(gEndingTextureBuffer, 0x5000);
    (*((void (**)(u8 *, s32)) njInitTextureSlot))(gEndingTexMemList, 0x80);
    (*((void (**)(void (*)(void))) njSetVSyncFunctionSlot))(EndingVsyncCallback);
    TextInit();
    D_0017FA40.ang = 0;
    D_0017FA40.tlist = &endingTexList;
    D_0017FA40.sy = D_0017FA40.sx = 1.0f;
    D_0017FA40.tanim = (NJS_TEXANIM *)&D_0017FA18;
    gEndingWorkBuffer = ((s32 (*)(s32)) *(s32 *) memAllocSlot)(0x4000);
    gEndingSoundHandles.unkC = -1;
    gEndingSoundHandles.unk0 = -1;
    gEndingSoundHandles.unk10 = -1;
    gEndingSoundHandles.unk4 = -1;
    SoundInit();
    gEndingSoundHandles.unk0 = SoundPlayOnce(0x6C1);
    EndingLoadResources();
    EndingInitTextTextures();
    endingFade.active = 1;
    endingFade.alpha = 1.0f;
    endingFade.depth = -1.0f;
    endingFade.step = -0.15f;
    endingFade.target = 0.0f;
    endingFade.color = 0;
    EndingInitLineQuads();
    njFadeDisable();
}

/* releases everything; stops if memory has leaked */
void EndingShutdown(void) {
    njSetVSyncFunction(0);
    (*((void (**)(struct NJS_TEXLIST *)) njReleaseTextureSlot))(&endingTexList);
    EndingHeapFree(gEndingWorkBuffer);
    EndingHeapFree(gEndingTextureBuffer);
    EndingHeapFree(gArchiveDirectory);
    EndingHeapFree(D_00182864);
    func_00258FB8();
    IpPanelUpdate();
    TextFree(1);
    SoundManagerFree();
    EndingGdFsChangeDirRetry(D_00182F00);
    syMallocStat(&D_0017FA80, &D_0017FA84);
    D_0017FA88 = njCalcTexture(0);
    D_0017FA90 = njCalcTexture(2);
    D_0017FA8C = njCalcTexture(1);
    if (((((D_0017FA80 != D_0017FA6C) || (D_0017FA84 != D_0017FA70)) || (D_0017FA88 != D_0017FA74)) || (D_0017FA90 != D_0017FA7C)) || (D_0017FA8C != D_0017FA78)) {
        for (;;) {
            (*((void (**)(s32, char *, s32, s32)) njPrintSlot))(0x20003, STR_00182F08, D_0017FA6C, D_0017FA80);
            (*((void (**)(s32, char *, s32, s32)) njPrintSlot))(0x20004, STR_00182F28, D_0017FA70, D_0017FA84);
            (*((void (**)(s32, char *, s32, s32)) njPrintSlot))(0x20005, STR_00182F48, D_0017FA74, D_0017FA88);
            (*((void (**)(s32, char *, s32, s32)) njPrintSlot))(0x20006, STR_00182F68, D_0017FA7C, D_0017FA90);
            (*((void (**)(s32, char *, s32, s32)) njPrintSlot))(0x20007, STR_00182F88, D_0017FA78, D_0017FA8C);
            vmsLcdUpdateBoot();
            njWaitVSync();
        }
    }
}

/* the soft reset the other programs take; nothing here */
void EndingSoftReset(void) {
}

void EndingVsyncCallback(void) {
    gEndingVsyncCount += 1;
    gEndingVsyncTotal += 1;
}

/* one frame: scrolls the lines, fetching a new one at intervals; -1 once it has faded out */
s32 EndingUpdate(void) {
    s8 status[0x10];
    sdUpdate();
    (*((void (**)(s32)) njTextureFilterModeSlot))(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    (*((s32 (**)(s32, s8 *)) sdGetStatusSlot))(gEndingSoundHandles.unk0, status);
    if (status[0] == 2) {
        SoundPlay(gEndingSoundHandles.unk0, 0x6C1);
        SoundSetVolume(gEndingSoundHandles.unk0, 0xFF, 0);
    }
    gEndingPad = (*((s32 (**)(s32)) padGetPeripheralSlot))(1);
    D_0017FA40.tlist = &endingTexList;
    D_0017FA40.p.x = 0;
    D_0017FA40.p.y = 0;
    (*((void (**)(NJS_SPRITE *, s32, s32, f32)) njDrawSprite2DSlot))(&D_0017FA40, 0, 0x21, -32.0f);
    EndingDrawLines();
    FadeDraw(&endingFade);
    SoundUpdateSlots();
    gEndingFrames++;
    if (gEndingIsPal == 1) {
        if (((u32)gEndingFrames % 20) == 0) {
            if (D_0017FA18.count >= 0x14) {
                D_0017FA18.count = 0;
            }
            if (EndingNextLine() == 0) {
                gEndingEmptyLines++;
            } else {
                D_0017FA18.count++;
                gEndingLineNumber++;
            }
        }
    } else {
        if (((u32)gEndingFrames % 24) == 0) {
            if (D_0017FA18.count >= 0x18) {
                D_0017FA18.count = 0;
            }
            if (EndingNextLine() == 0) {
                gEndingEmptyLines++;
            } else {
                D_0017FA18.count++;
                gEndingLineNumber++;
            }
        }
    }
    if (gEndingEmptyLines == 0x2C) {
        FadeBegin(1);
    } else if (gEndingEmptyLines >= 0x2F) {
        gEndingResult = PROGRAM_TITLE;
        SoundStopAll();
        return -1;
    }
    return 0;
}
