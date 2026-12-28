#include "common.h"

extern s8 D_002372BB;
extern u16 D_002397EC;
extern u8 *D_00236E48;
extern s32 D_00237388;
extern s32 D_0024683C;
extern s32 D_00246A74;
extern s32 D_00246A78;

s32 func_001A2980(s32 arg);
s32 func_001A2D20(u8 arg);
void func_001C72D0(s32 arg);
void func_00208BF0(s32 buffer);
void EvtScnrFlagSet(s32 flag, s32 value);
void EvtScnrPadUpdate(s32 arg);
void func_00188CE8(void);
s32 EvtScnrFlagGet(s32 flag);
void func_001A1E50(s32 arg);
void func_001A2628(void);

s32 func_001A1CC8(void) {
    s32 done;
    switch (D_002372BB) {
        case 0:
            if ((D_002397EC & 0xF000) != 0xE000) {
            func_001A2980(0);
        } else {
            done = func_001A2D20(*D_00236E48);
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
            EvtScnrFlagSet(0x8D0, 0);
            do {
            }
            while (0);
            (*(s32 **)0x104010)[0] = 0;
            EvtScnrFlagSet(0x8D0, 0);
            EvtScnrPadUpdate(D_00237388);
            if (D_002397EC & 1) {
                if (D_0024683C >= 5) {
                    D_0024683C = 4;
                }
            }
            func_00208BF0(D_00246A78);
            func_00188CE8();
        }
            if (EvtScnrFlagGet(0x8DF)) {
            func_001A1E50(0x11);
        } else {
            func_001A1E50(1);
        }
            func_001A2628();
            D_002372BB++;
            break;
    }
    if (D_002372BB == 2) {
        D_002372BB = 0;
        return 1;
    }
    return 0;
}
