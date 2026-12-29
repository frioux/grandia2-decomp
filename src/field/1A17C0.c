#include "common.h"
#include "slots.h"

extern s32 gMenuMemberCount; /* number of choices; -1: none */
extern s32 gMenuMembers[];
extern s32 gMenuRandomMember; /* the one drawn */

s32 EvtScnrFlagGet(s32 flag);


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

typedef struct {
    u8 pad0[0xC0];
} PageWork;

typedef struct {
    u8 pad0[0xC8];
    s32 cardPort; /* what SaveCardOpen takes */
} PageData;

extern s8 gMenuOpenStep;
extern s8 gMenuOpenWait;
extern PageData gMenuState;
extern void *gMenuPackData;
extern void *gMenuEntryLists;
extern void *gMovingWindows;
extern void *gSaveFileBuffer;
extern void *D_002395BC;
extern void *D_002395C0;
extern u16 gMenuPage;
extern s32 gFieldMenuDir;
extern void *gMenuSaveList;
extern void *gMenuPartyChanges;
extern void *gMenuCardIcons;
extern void *gMcMountArea;
extern u8 *gFieldWorkBuffer;
extern s32 gMenuListTop;
extern s32 gMenuItemListTop;
extern s32 gMenuSoundModeStereo;
extern u8 *gMenuWorkBlock;
extern u8 *gMenuCardWorkBlock;

void *FieldHeapAlloc(s32 size);
s32 EvtScnrFlagGet(s32 flag);
void SndFadeOutEmitters(void);
s32 MenuCardLoadIcons(void);
void MenuFreeTextures(s32 value);
void MenuSetupShopLabels(void);
void MenuLoadFaceTextures(s32 value);
s32 MenuLoadResources(u8 which);
void MenuSetupCommandLabels(void);
void MenuSetupScreenLabels(void);
void MenuBuildPartyOrder(void);
void MenuBuildOwnedSetSkills(void);
void MenuSetupPageText(void);
s32 MenuMemberPanelSetState(s32 a, s32 b, s32 c);
s32 MenuLoadResourcePack(void);
void MenuWheelInit(void);
void SaveCardOpen(s32 value);
void SaveMessageDraw(s32 value);
void FadeGet(f32 *sin, f32 *cos);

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
                D_002395BC = p;
                p += 0xE88;
                D_002395C0 = p;
                p += 0x804;
                gMenuCardIcons = p;
                p += 0x5004;
                gMcMountArea = p;
            }
            SaveCardOpen(gMenuState.cardPort);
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
