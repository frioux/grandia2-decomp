#include "common.h"
#include "slots.h"

extern s32 gMenuMemberCount; /* number of choices; -1: none */
extern s32 gMenuMembers[];
extern s32 D_002467F8; /* the one drawn */

s32 EvtScnrFlagGet(s32 flag);


s32 MenuPickRandomMember(void) {
    s32 n;

    n = gMenuMemberCount + 1;
    D_002467F8 += 0; /* emits nothing; the disc's registers need it */
    if (n != 0) {
        n = syRand() % gMenuMemberCount + 1;
    }
    D_002467F8 = n;
    if (n >= gMenuMemberCount) {
        if (EvtScnrFlagGet(0x8CD) != 0) {
            D_002467F8 = 8;
        } else if (EvtScnrFlagGet(0x8CE) != 0) {
            D_002467F8 = 7;
        } else {
            D_002467F8 = 0;
        }
    } else {
        D_002467F8 = gMenuMembers[n];
    }
    return D_002467F8;
}

typedef struct {
    u8 pad0[0xC0];
} PageWork;

typedef struct {
    u8 pad0[0xC8];
    s32 unkC8;
} PageData;

extern s8 gMenuOpenStep;
extern s8 D_002372BA;
extern PageData gMenuState;
extern void *D_00236E38;
extern void *gMenuEntryLists;
extern void *gMovingWindows;
extern void *D_002395B8;
extern void *D_002395BC;
extern void *D_002395C0;
extern u16 gMenuPage;
extern s32 D_0023A354;
extern void *D_0023A390;
extern void *gMenuPartyChanges;
extern void *D_0023A3AC;
extern void *D_0023A3B0;
extern u8 *gFieldWorkBuffer;
extern s32 gMenuListTop;
extern s32 D_00246838;
extern s32 D_00246870;
extern u8 *D_00246A74;
extern u8 *D_00246A78;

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
void func_00204AE0(s32 value);
void SaveMessageDraw(s32 value);
void func_00222518(f32 *sin, f32 *cos);

s32 MenuOpenStep(void) {
    f32 sin;
    f32 cos;
    s32 answer;
    s32 done;

    func_00222518(&sin, &cos);
    switch (gMenuOpenStep) {
    case 0:
        if (!EvtScnrFlagGet(0x8DF)) {
            SndFadeOutEmitters();
        }
        gdFsSetDir(D_0023A354);
        MenuMemberPanelSetState(4, 0, 1);
        MenuBuildPartyOrder();
        if ((gMenuPage & 0xF000) != 0xE000) {
            MenuBuildOwnedSetSkills();
            D_00246A74 = FieldHeapAlloc(0x8000);
            (*(s32 (**)(void *, s32, s32))memsetSlot)(D_00246A74, 0, 0x8000);
            {
                u8 *p = D_00246A74;

                gMenuPartyChanges = p;
                p += 0xE0;
                gMovingWindows = p;
                p += 0x140;
                gMenuEntryLists = p;
                p += 0x1800;
                D_00236E38 = p;
            }
        } else {
            D_00246A78 = FieldHeapAlloc(0x19000);
            (*(s32 (**)(void *, s32, s32))memsetSlot)(D_00246A78, 0, 0x19000);
            {
                u8 *p = D_00246A78;

                D_0023A390 = p;
                p += 0x568;
                D_002395B8 = p;
                p += 0x2404;
                D_002395BC = p;
                p += 0xE88;
                D_002395C0 = p;
                p += 0x804;
                D_0023A3AC = p;
                p += 0x5004;
                D_0023A3B0 = p;
            }
            func_00204AE0(gMenuState.unkC8);
            gMenuPartyChanges = 0;
        }
        (*(s32 (**)(void *, s32, s32))memsetSlot)(&gMenuState, 0, 0xC0);
        gMenuListTop = 0;
        D_00246838 = 0;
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
            D_002372BA = 0;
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
        if (D_002372BA < 0xA && done) {
            D_002372BA++;
        } else {
            D_002372BA = 0;
            gMenuOpenStep++;
        }
        break;
    case 6:
        done = syCfgGetSoundMode(&answer);
        if (D_002372BA < 0xA && done) {
            D_002372BA++;
        } else {
            if (answer == 0) {
                D_00246870 = 0;
            } else if (answer == 1) {
                D_00246870 = answer;
            }
            D_002372BA = 0;
            gMenuOpenStep++;
        }
        break;
    case 7:
        done = (*(s32 (**)(void))syCfgExitSlot)();
        if (D_002372BA < 0xA && done) {
            D_002372BA++;
        } else {
            D_002372BA = 0;
            gMenuOpenStep++;
        }
        break;
    }
    if (gMenuOpenStep == 8) {
        gMenuOpenStep = 0;
        D_002372BA = 0;
        return 1;
    }
    return 0;
}
