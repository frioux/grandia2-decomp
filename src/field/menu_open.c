/*
 * Opening and closing the menu.
 */
#include "common.h"
#include "slots.h"
#include "field_menu_state.h"

typedef struct {
    s16 pad0[8];
    u16 glyph; /* one more for each row */
    u16 pad12;
} Label;

typedef struct {
    u8 pad0[0xA0];
    Label row;
} Labels;

typedef struct {
    u8 pad0[0xC0];
} PageWork;

extern Labels gMenuColumnCell;
extern s32 gMenuCellColumnCount;
extern s32 gScreenScaleIndex;
extern s32 gFieldMenuDir;
extern s8 gMenuCardIconStep; /* step */
extern s32 gMenuReadRequests[9];
extern u8 *gMenuCardIcons;
u8 FieldReadStart(s32 file, s32 part, void *(*alloc)(s32));
extern s32 gMenuMemberCount; /* number of choices; -1: none */
extern s32 gMenuMembers[];
extern s32 gMenuRandomMember; /* the one drawn */
extern s8 gMenuOpenStep;
extern s8 gMenuOpenWait;
extern void *gMenuPackData;
extern void *gMenuEntryLists;
extern void *gMovingWindows;
extern void *gSaveFileBuffer;
extern void *gSaveNewImage;
extern void *gSaveVisual;
extern u16 gMenuPage;
extern void *gMenuSaveList;
extern void *gMenuPartyChanges;
extern void *gMcMountArea;
extern u8 *gFieldWorkBuffer;
extern s32 gMenuListTop;
extern s32 gMenuItemListTop;
extern s32 gMenuSoundModeStereo;
extern u8 *gMenuWorkBlock;
extern u8 *gMenuCardWorkBlock;
extern s8 gMenuCloseStep;
extern u8 *gSaveMenuSetPtr;
extern s32 gSaveCardPort;
extern s32 gMenuCardTopRow;

void MenuDrawTextCell(f32 x, f32 y, Label *label, s32 arg);
s32 EvtScnrFlagGet(u16 flag);
void MenuFreeTextures(s32 mask);
extern void MenuLoadItemTextures();
extern void MenuLoadPalettes();
void MenuSetupStatusLabels(void);
void MenuSetupShopLabels(void);
extern void EvtMsgTileGridClear();
extern s32 ScriptFlagsGet(s32, s32);
void *FieldHeapAlloc(s32 size);
s32 FieldReadState(s32 request);
s32 FieldReadSectors(s32 request);
void *FieldReadData(s32 request);
s32 FieldReadFree(s32 request);
void FieldHeapFree(void *block);
void SndFadeOutEmitters(void);
void MenuLoadFaceTextures(s32 kind);
s32 MenuLoadResources(u8 which);
void MenuSetupCommandLabels(void);
void MenuSetupScreenLabels(void);
void MenuBuildPartyOrder(void);
void MenuBuildOwnedSetSkills(void);
void MenuSetupPageText(void);
s32 MenuMemberPanelSetState(s32 a, s32 b, s32 c);
s32 MenuLoadResourcePack(void);
void MenuWheelInit(void);
void SaveCardOpen(s32 port);
void SaveMessageDraw(s32 value);
void FadeGet(s32 *color, f32 *alpha);
void MenuApplyPartyChanges(s32 arg);
void EvtScnrFlagSet(s32 flag, s32 value);
void SaveCardClose(s32 arg);
void MenuOpenFlagsClear(void);

s32 MenuCardLoadIcons(void);

/* draws a column of cells, each with the next glyph */
void MenuDrawCellColumn(s32 x, s32 y) {
    Label label = gMenuColumnCell.row;
    s32 i;

    for (i = 0; i < gMenuCellColumnCount; i++) {
        MenuDrawTextCell(x, i * 0x18 + y, &label, 0);
        label.glyph++;
    }
}

void MenuTextReset(void) {
    gdFsSetDir(gFieldMenuDir);
    gScreenScaleIndex = 3;
    EvtMsgTileGridClear();
    if (!((EvtScnrFlagGet(0x8DF) == 0) || (ScriptFlagsGet(0x1A, 7) == 2)))
        return;
    MenuFreeTextures(1);
    MenuLoadItemTextures();
    MenuLoadPalettes();
    if (EvtScnrFlagGet(0x8DF) != 0) {
        MenuSetupShopLabels();
    } else {
        MenuSetupStatusLabels();
    }
}

/* Loads the nine parts of file 0xA4; returns 1 when done. */
s32 MenuCardLoadIcons(void) {
    s32 i;

    switch (gMenuCardIconStep) {
    case 0:
        gMenuCardIconStep++;
        break;
    case 1:
        for (i = 0; i < 9; i++) {
            gMenuReadRequests[i] = FieldReadStart(0xA4, i, FieldHeapAlloc);
        }
        gMenuCardIconStep++;
        break;
    default: {
        s32 request = gMenuReadRequests[gMenuCardIconStep - 2];

        if (FieldReadState(request) == 2) {
            u8 *dest = gMenuCardIcons + ((gMenuCardIconStep - 2) << 11);
            s32 sectors = FieldReadSectors(request);
            void *data = FieldReadData(request);

            njMemCopy(dest, data, sectors << 11);
            FieldHeapFree(data);
            FieldReadFree(request);
            gMenuCardIconStep++;
        }
        break;
    }
    }
    if (gMenuCardIconStep == 0xB) {
        gMenuCardIconStep = 0;
        return 1;
    }
    return 0;
}

void MenuStub(void) {
}

/* draws one of the members, or the extra ones the script flags add */
s32 MenuPickRandomMember(void) {
    s32 n;

    n = gMenuMemberCount + 1;
    gMenuRandomMember += 0; /* emits nothing; the disc's registers need it */
    if (n != 0) {
        n = syRand() % gMenuMemberCount + 1;
    }
    gMenuRandomMember = n;
    if (n >= gMenuMemberCount) {
        if (EvtScnrFlagGet(0x8CD) != 0) {
            gMenuRandomMember = 8;
        } else if (EvtScnrFlagGet(0x8CE) != 0) {
            gMenuRandomMember = 7;
        } else {
            gMenuRandomMember = 0;
        }
    } else {
        gMenuRandomMember = gMenuMembers[n];
    }
    return gMenuRandomMember;
}

/* one frame of opening the menu (or the save card screen); 1 when it is open */
s32 MenuOpenStep(void) {
    f32 sin;
    f32 cos;
    s32 answer;
    s32 done;

    FadeGet(&sin, &cos);
    switch (gMenuOpenStep) {
    case 0:
        if (!EvtScnrFlagGet(0x8DF)) {
            SndFadeOutEmitters();
        }
        gdFsSetDir(gFieldMenuDir);
        MenuMemberPanelSetState(4, 0, 1);
        MenuBuildPartyOrder();
        if ((gMenuPage & 0xF000) != 0xE000) {
            MenuBuildOwnedSetSkills();
            gMenuWorkBlock = FieldHeapAlloc(0x8000);
            (*(s32 (**)(void *, s32, s32))memsetSlot)(gMenuWorkBlock, 0, 0x8000);
            {
                u8 *p = gMenuWorkBlock;

                gMenuPartyChanges = p;
                p += 0xE0;
                gMovingWindows = p;
                p += 0x140;
                gMenuEntryLists = p;
                p += 0x1800;
                gMenuPackData = p;
            }
        } else {
            gMenuCardWorkBlock = FieldHeapAlloc(0x19000);
            (*(s32 (**)(void *, s32, s32))memsetSlot)(gMenuCardWorkBlock, 0, 0x19000);
            {
                u8 *p = gMenuCardWorkBlock;

                gMenuSaveList = p;
                p += 0x568;
                gSaveFileBuffer = p;
                p += 0x2404;
                gSaveNewImage = p;
                p += 0xE88;
                gSaveVisual = p;
                p += 0x804;
                gMenuCardIcons = p;
                p += 0x5004;
                gMcMountArea = p;
            }
            SaveCardOpen(gMenuState.card.port);
            gMenuPartyChanges = 0;
        }
        (*(s32 (**)(void *, s32, s32))memsetSlot)(&gMenuState, 0, 0xC0);
        gMenuListTop = 0;
        gMenuItemListTop = 0;
        gMenuOpenStep++;
        break;
    case 1:
        if ((gMenuPage & 0xF000) != 0xE000) {
            done = MenuLoadResourcePack();
        } else {
            done = MenuCardLoadIcons();
        }
        if (done) {
            gMenuOpenStep++;
        }
        break;
    case 2:
        if ((gMenuPage & 0xF000) != 0xE000) {
            MenuWheelInit();
        }
        gMenuOpenStep++;
        break;
    case 3:
        if (!(cos < 1.0f)) {
            gMenuOpenStep++;
        }
        break;
    case 4:
        if ((gMenuPage & 0xF000) != 0xE000) {
            MenuLoadFaceTextures(1);
            done = 1;
        } else {
            done = MenuLoadResources(0x63);
        }
        if (done) {
            gMenuOpenWait = 0;
            gMenuOpenStep++;
        }
        break;
    case 5:
        MenuFreeTextures(0x10);
        if (EvtScnrFlagGet(0x8DF)) {
            MenuSetupShopLabels();
        }
        MenuSetupCommandLabels();
        if ((gMenuPage & 0xF000) == 0xE000) {
            MenuSetupScreenLabels();
            SaveMessageDraw(0);
        }
        MenuSetupPageText();
        (*(s32 (**)(u8 *, s32, s32))memsetSlot)(gFieldWorkBuffer, 0, 0x4000);
        done = (*(s32 (**)(u8 *))syCfgInitSlot)(gFieldWorkBuffer);
        if (gMenuOpenWait < 0xA && done) {
            gMenuOpenWait++;
        } else {
            gMenuOpenWait = 0;
            gMenuOpenStep++;
        }
        break;
    case 6:
        done = syCfgGetSoundMode(&answer);
        if (gMenuOpenWait < 0xA && done) {
            gMenuOpenWait++;
        } else {
            if (answer == 0) {
                gMenuSoundModeStereo = 0;
            } else if (answer == 1) {
                gMenuSoundModeStereo = answer;
            }
            gMenuOpenWait = 0;
            gMenuOpenStep++;
        }
        break;
    case 7:
        done = (*(s32 (**)(void))syCfgExitSlot)();
        if (gMenuOpenWait < 0xA && done) {
            gMenuOpenWait++;
        } else {
            gMenuOpenWait = 0;
            gMenuOpenStep++;
        }
        break;
    }
    if (gMenuOpenStep == 8) {
        gMenuOpenStep = 0;
        gMenuOpenWait = 0;
        return 1;
    }
    return 0;
}

/* one frame of closing the menu; 1 when it is closed */
s32 MenuCloseStep(void) {
    s32 done;
    switch (gMenuCloseStep) {
        case 0:
            if ((gMenuPage & 0xF000) != 0xE000) {
            MenuLoadFaceTextures(0);
        } else {
            done = MenuLoadResources(*gSaveMenuSetPtr);
        }
            if (done) {
            gMenuCloseStep++;
        }
            break;
        case 1:
            if ((gMenuPage & 0xF000) != 0xE000) {
            MenuApplyPartyChanges(1);
            FieldHeapFree(gMenuWorkBlock);
        } else {
            EvtScnrFlagSet(0x8D0, 0);
            (*(s32 **)0x104010)[0] = 0;
            EvtScnrFlagSet(0x8D0, 0);
            SaveCardClose(gSaveCardPort);
            if (gMenuPage & 1) {
                if (gMenuCardTopRow >= 5) {
                    gMenuCardTopRow = 4;
                }
            }
            FieldHeapFree(gMenuCardWorkBlock);
            MenuOpenFlagsClear();
        }
            if (EvtScnrFlagGet(0x8DF)) {
            MenuFreeTextures(0x11);
        } else {
            MenuFreeTextures(1);
        }
            MenuSetupStatusLabels();
            gMenuCloseStep++;
            break;
    }
    if (gMenuCloseStep == 2) {
        gMenuCloseStep = 0;
        return 1;
    }
    return 0;
}
