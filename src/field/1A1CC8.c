#include "common.h"

extern s8 D_002372BB;
extern u16 D_002397EC;
extern u8 *D_00236E48;
extern s32 D_00237388;
extern s32 D_0024683C;
extern s32 D_00246A74;
extern s32 D_00246A78;

s32 func_001A2980(s32 arg);
s32 MenuLoadResources(u8 arg);
void func_001C72D0(s32 arg);
void func_00208BF0(s32 buffer);
void ScriptFlagSet(s32 flag, s32 value);
void func_00204C08(s32 arg);
void func_00188CE8(void);
s32 ScriptFlagTest(s32 flag);
void func_001A1E50(s32 arg);
void MenuSetupStatusLabels(void);

s32 func_001A1CC8(void) {
    s32 done;
    switch (D_002372BB) {
        case 0:
            if ((D_002397EC & 0xF000) != 0xE000) {
            func_001A2980(0);
        } else {
            done = MenuLoadResources(*D_00236E48);
        }
            if (done) {
            D_002372BB++;
        }
            break;
        case 1:
            if ((D_002397EC & 0xF000) != 0xE000) {
            func_001C72D0(1);
            func_00208BF0(D_00246A74);
        } else {
            ScriptFlagSet(0x8D0, 0);
            do {
            }
            while (0);
            (*(s32 **)0x104010)[0] = 0;
            ScriptFlagSet(0x8D0, 0);
            func_00204C08(D_00237388);
            if (D_002397EC & 1) {
                if (D_0024683C >= 5) {
                    D_0024683C = 4;
                }
            }
            func_00208BF0(D_00246A78);
            func_00188CE8();
        }
            if (ScriptFlagTest(0x8DF)) {
            func_001A1E50(0x11);
        } else {
            func_001A1E50(1);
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
