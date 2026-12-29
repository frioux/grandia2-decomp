/*
 * The title program: its main loop, setting up and shutting down the display
 * and the libraries, and the debug print.
 */
#include "common.h"
#include "field_draw.h"
#include "slots.h"
#include "card.h"
#include "title_menu.h"

/* gTitleSoundHandles: the streams and voices held for the program's life */
typedef struct {
    s32 unk0; /* the music */
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Slots;

extern s32 gTitleIdleFrames;
extern s32 gTitleResult;
extern volatile s32 gTitleVsyncCount;
extern volatile s32 gTitleVsyncTotal;
extern s32 *gTitleSaveData;
extern s32 gTitleDebugColor;
extern u32 gTitleCardFlags;
extern s32 gTitleDebugNumber;
extern NJS_SPRITE gTitleSprite;
extern s32 gTitleStartMemFree; /* memory and texture memory free at the start */
extern s32 gTitleStartMemBiggest;
extern s32 gTitleStartTextureCalc0;
extern s32 gTitleStartTextureCalc1;
extern s32 gTitleStartTextureCalc2;
extern s32 gTitleEndMemFree; /* the same at the end */
extern s32 gTitleEndMemBiggest;
extern s32 gTitleEndTextureCalc0;
extern s32 gTitleEndTextureCalc1;
extern s32 gTitleEndTextureCalc2;
extern Slots gTitleSoundHandles;
extern ScreenFade titleFade;
extern void *gTitleTextureBuffer;
extern struct NJS_TEXLIST titleScreenTexList;
extern s32 gCardCursor[4][3]; /* the card screen's cursor, and what follows it */
extern u8 gTitleTexMemList[];
extern void *gTitleWorkBuffer;
extern s32 gTitleDirectoryBuffer;
extern s32 gArchiveDirectory;
extern NJS_TEXANIM gTitleTexAnims;

extern s32 TitleGccMain();
extern s32 TitleMenuUpdate();
extern void TitleLoadResources(void);
extern void TitleLoadDirectories();
extern void TitleLoadIni(void);
extern void TitleHeapFree();
extern s32 TitleIsDebugMode();
extern s32 TitleGetDebugPrintFlags();
extern void CardInit();
extern s32 CardExit();
extern void CardAllocBuffers();
extern s32 CardFreeBuffers();
extern void CardCheckPorts();
extern CardPort *CardGetPort(s32);
extern void TextInit();
extern s32 TextFree();
extern void SoundInit();
extern s32 SoundManagerFree();
extern s32 SoundPlayOnce();
void TitleInit();
void TitleShutdown(void);
void TitleVsyncCallback(void);

/* runs the title screen until something else is chosen; returns what to run next */
s32 TitleMain(s32 argument, s32 saveData) {
    s32 done;

    TitleGccMain();
    (*(s32 (**)(char *))scePrintfSlot)(STR_0018CA80);
    (*(s32 (**)(s32))njSetBorderColorSlot)(0);

    gTitleResult = argument;
    gTitleSaveData = (s32 *)saveData;
    TitleInit();
    gTitleIdleFrames = 0;
    do {
        gTitleVsyncCount = 0;
        done = TitleMenuUpdate();
        sdUpdate();
        if (gTitleVsyncCount == 0 && gTitleVsyncCount == 0) {
            do {
            } while (gTitleVsyncCount == 0);
        }
        vmsLcdUpdateBoot();
        njWaitVSync();
    } while (done == 0);
    TitleShutdown();
    return gTitleResult;
}

void TitleInit(void) {
    s32 *flags;
    s32 mode;
    f32 scale;
    s32 i;
    s32 j;
    switch (syCblCheckBroadcast()) {
    case 1:
        scale = 1.0f;
        mode = 1;
        break;
    case 0:
        mode = 0x38;
        scale = 0.91f;
        break;
    case 2:
        mode = 0x3A;
        scale = 1.09f;
        break;
    }
    njChangeSystem(mode, 0, scale);
    (*((void (**)(s32, s32)) func_002510C0_4Slot))(0xF, 6);
    njAdjustDisplay(0, 0);
    njSetBackColor(0, 0, 0);
    njInitVertexBuffer(0x27100, 0, 0x27100, 0, 0);
    syMallocStat(&gTitleStartMemFree, &gTitleStartMemBiggest);
    gTitleStartTextureCalc0 = njCalcTexture(0);
    gTitleStartTextureCalc2 = njCalcTexture(2);
    gTitleStartTextureCalc1 = njCalcTexture(1);
    njInitPrint(0, 0, 0);
    (*((void (**)(s32)) njPrintSizeSlot))(0x10);
    (*((void (**)(s32)) njPrintColorSlot))(gTitleDebugColor);
    gTitleTextureBuffer = (*((s32 *(**)(s32)) memAllocSlot))(0x5000);
    njInitTextureBuffer(gTitleTextureBuffer, 0x5000);
    (*((void (**)(u8 *, s32)) njInitTextureSlot))(gTitleTexMemList, 0x80);
    (*((void (**)(s32)) njPrintColorSlot))(gTitleDebugColor);
    (*((void (**)(void (*)(void))) njSetVSyncFunctionSlot))(TitleVsyncCallback);
    flags = *((s32 **)0x10400C);
    *flags &= ~1;
    TitleLoadDirectories();
    TitleLoadIni();
    TextInit();
    gTitleSprite.sx = 1.0f;
    gTitleSprite.ang = 0;
    gTitleSprite.sy = 1.0f;
    gTitleSprite.tlist = &titleScreenTexList;
    gTitleSprite.tanim = &gTitleTexAnims;
    CardInit();
    gTitleWorkBuffer = (*((s32 *(**)(s32)) memAllocSlot))(0x10000);
    (*((void (**)(void *, s32, s32)) memsetSlot))(gTitleWorkBuffer, 0, 0x10000);
    CardAllocBuffers();
    gTitleSoundHandles.unk4 = -1;
    gTitleSoundHandles.unkC = -1;
    gTitleSoundHandles.unk0 = -1;
    do {
        gTitleSoundHandles.unk10 = -1;
    } while (0); /* matching quirk */
    SoundInit();
    gTitleSoundHandles.unk0 = SoundPlayOnce(0x6BC);
    TitleLoadResources();
    gTitleDebugNumber = (*gTitleSaveData) & 0x7F;
    ((s32 (*)(void *, s32, s32)) (*((s32 *) 0x10199C)))(gTitleSaveData, 0, CARD_SAVE_DATA_SIZE);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 3; j++) {
            gCardCursor[i][j] = 0;
        }
    }
    titleFade.active = 1;
    titleFade.depth = 1.25f;
    titleFade.alpha = 1.0f;
    titleFade.color = 0;
    titleFade.target = 0.0f;
    titleFade.step = -0.06f;
    CardCheckPorts(0xFF, &gTitleCardFlags);
    njFadeDisable();
}

/* releases everything; with debugging on, stops if memory has leaked */
void TitleShutdown(void) {
    **(volatile s32 **)0x104010 = 0; /* vmsLcdFrame */
    /* matching quirk: this slot read through an s32 */
    ((void (*)(s32)) (*((s32 *) 0x100A3C)))(0);
    (*(void (**)(struct NJS_TEXLIST *))njReleaseTextureSlot)(&titleScreenTexList);
    CardFreeBuffers();
    (*(void (**)(s32))memFreeSlot)(gTitleWorkBuffer);
    TitleHeapFree(gTitleTextureBuffer);
    TitleHeapFree(gArchiveDirectory);
    TitleHeapFree(gTitleDirectoryBuffer);
    func_00258FB8();
    IpPanelUpdate();
    TextFree(1);
    CardExit();
    SoundManagerFree();
    syMallocStat(&gTitleEndMemFree, &gTitleEndMemBiggest);
    gTitleEndTextureCalc0 = njCalcTexture(0);
    gTitleEndTextureCalc2 = njCalcTexture(2);
    gTitleEndTextureCalc1 = njCalcTexture(1);
    if (TitleIsDebugMode() != 0) {
        if (((((gTitleEndMemFree != gTitleStartMemFree) || (gTitleEndMemBiggest != gTitleStartMemBiggest)) || (gTitleEndTextureCalc0 != gTitleStartTextureCalc0)) || (gTitleEndTextureCalc2 != gTitleStartTextureCalc2)) || (gTitleEndTextureCalc1 != gTitleStartTextureCalc1)) {
            for (;;) {
                (*(void (**)(s32, char *, s32, s32))njPrintSlot)(0x20003, STR_0018CA90, gTitleStartMemFree, gTitleEndMemFree);
                (*(void (**)(s32, char *, s32, s32))njPrintSlot)(0x20004, STR_0018CAB0, gTitleStartMemBiggest, gTitleEndMemBiggest);
                (*(void (**)(s32, char *, s32, s32))njPrintSlot)(0x20005, STR_0018CAD0, gTitleStartTextureCalc0, gTitleEndTextureCalc0);
                (*(void (**)(s32, char *, s32, s32))njPrintSlot)(0x20006, STR_0018CAF0, gTitleStartTextureCalc2, gTitleEndTextureCalc2);
                (*(void (**)(s32, char *, s32, s32))njPrintSlot)(0x20007, STR_0018CB10, gTitleStartTextureCalc1, gTitleEndTextureCalc1);
                vmsLcdUpdateBoot();
                njWaitVSync();
            }
        }
    }
}

/* the soft reset the other programs take; nothing here */
void TitleSoftReset(void) {
}

void TitleVsyncCallback(void) {
    gTitleVsyncCount += 1;
    gTitleVsyncTotal += 1;
}

/* memory and card figures, chosen by the debug print flags */
void TitlePrintDebugInfo(void) {
    s32 x;
    s32 y;
    s32 i;
    s32 n;
    s32 id;

    if (TitleGetDebugPrintFlags() & 1) {
        (*(s32 (**)(s32 *, s32 *))syMallocStatSlot)(&x, &y);
        (*(s32 (**)(s32, char *))njPrintCSlot)(0x140002, STR_0018CB30);
        (*(s32 (**)(s32, char *, s32))njPrintSlot)(0x140003, STR_0018CB40, x);
        (*(s32 (**)(s32, char *, s32))njPrintSlot)(0x140004, STR_0018CB50, y);
    }
    if (TitleGetDebugPrintFlags() & 2) {
        (*(s32 (**)(s32, char *))njPrintCSlot)(0x140002, STR_0018CB60);
        i = 0;
        do {
            n = CardGetPort(i)->workArea;
            id = (i + 3) | 0x140000;
            i++;
            (*(void (**)(s32, char *, s32))njPrintSlot)(id, STR_0018CB70, n);
        } while (i < 4);
    }
}
