#include "common.h"

extern s8 D_002372BB;
extern u16 gMenuPage;
extern u8 *D_00236E48;
extern s32 D_00237388;
extern s32 D_0024683C;
extern s32 D_00246A74;
extern s32 D_00246A78;

s32 MenuLoadFaceTextures(s32 arg);
s32 MenuLoadResources(u8 arg);
void MenuApplyPartyChanges(s32 arg);
void FieldHeapFree(s32 buffer);
void EvtScnrFlagSet(s32 flag, s32 value);
void func_00204C08(s32 arg);
void func_00188CE8(void);
s32 EvtScnrFlagGet(s32 flag);
void MenuFreeTextures(s32 arg);
void MenuSetupStatusLabels(void);

s32 MenuCloseStep(void) {
    s32 done;
    switch (D_002372BB) {
        case 0:
            if ((gMenuPage & 0xF000) != 0xE000) {
            MenuLoadFaceTextures(0);
        } else {
            done = MenuLoadResources(*D_00236E48);
        }
            if (done) {
            D_002372BB++;
        }
            break;
        case 1:
            if ((gMenuPage & 0xF000) != 0xE000) {
            MenuApplyPartyChanges(1);
            FieldHeapFree(D_00246A74);
        } else {
            EvtScnrFlagSet(0x8D0, 0);
            (*(s32 **)0x104010)[0] = 0;
            EvtScnrFlagSet(0x8D0, 0);
            func_00204C08(D_00237388);
            if (gMenuPage & 1) {
                if (D_0024683C >= 5) {
                    D_0024683C = 4;
                }
            }
            FieldHeapFree(D_00246A78);
            func_00188CE8();
        }
            if (EvtScnrFlagGet(0x8DF)) {
            MenuFreeTextures(0x11);
        } else {
            MenuFreeTextures(1);
        }
            MenuSetupStatusLabels();
            D_002372BB++;
            break;
    }
    if (D_002372BB == 2) {
        D_002372BB = 0;
        return 1;
    }
    return 0;
}
