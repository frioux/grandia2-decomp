#include "common.h"

extern s8 gMenuCloseStep;
extern u16 gMenuPage;
extern u8 *gSaveMenuSetPtr;
extern s32 gSaveCardPort;
extern s32 gMenuCardTopRow;
extern s32 gMenuWorkBlock;
extern s32 gMenuCardWorkBlock;

s32 MenuLoadFaceTextures(s32 arg);
s32 MenuLoadResources(u8 arg);
void MenuApplyPartyChanges(s32 arg);
void FieldHeapFree(s32 buffer);
void EvtScnrFlagSet(s32 flag, s32 value);
void SaveCardClose(s32 arg);
void MenuOpenFlagsClear(void);
s32 EvtScnrFlagGet(s32 flag);
void MenuFreeTextures(s32 arg);
void MenuSetupStatusLabels(void);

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
