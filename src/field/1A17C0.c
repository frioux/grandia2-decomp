#include "common.h"

extern s32 D_0023739C; /* number of choices; -1: none */
extern s32 D_002373A0[];
extern s32 D_002467F8; /* the one drawn */

s32 ScriptFlagTest(s32 flag);

#define rand (*(s32 (**)(void))0x101970)

s32 func_001A17C0(void) {
    s32 n;

    n = D_0023739C + 1;
    D_002467F8 += 0; /* emits nothing; the disc's registers need it */
    if (n != 0) {
        n = rand() % D_0023739C + 1;
    }
    D_002467F8 = n;
    if (n >= D_0023739C) {
        if (ScriptFlagTest(0x8CD) != 0) {
            D_002467F8 = 8;
        } else if (ScriptFlagTest(0x8CE) != 0) {
            D_002467F8 = 7;
        } else {
            D_002467F8 = 0;
        }
    } else {
        D_002467F8 = D_002373A0[n];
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

extern s8 D_002372B9;
extern s8 D_002372BA;
extern PageData D_002372C0;
extern void *D_00236E38;
extern void *D_00237398;
extern void *D_0023848C;
extern void *D_002395B8;
extern void *D_002395BC;
extern void *D_002395C0;
extern u16 D_002397EC;
extern s32 D_0023A354;
extern void *D_0023A390;
extern void *D_0023A3A8;
extern void *D_0023A3AC;
extern void *D_0023A3B0;
extern u8 *D_0023A3D4;
extern s32 D_00246834;
extern s32 D_00246838;
extern s32 D_00246870;
extern u8 *D_00246A74;
extern u8 *D_00246A78;

void *FieldHeapAlloc(s32 size);
s32 ScriptFlagTest(s32 flag);
void SndFadeOutEmitters(void);
s32 func_001A1658(void);
void func_001A1E50(s32 value);
void MenuSetupShopLabels(void);
void func_001A2980(s32 value);
s32 MenuLoadResources(u8 which);
void MenuSetupCommandLabels(void);
void MenuSetupScreenLabels(void);
void MenuBuildPartyOrder(void);
void func_001A47E8(void);
void func_001ACFB8(void);
s32 func_001BD3F0(s32 a, s32 b, s32 c);
s32 func_001BEE50(void);
void func_001C01D8(void);
void func_00204AE0(s32 value);
void func_00205E10(s32 value);
void func_00222518(f32 *sin, f32 *cos);

s32 func_001A1880(void) {
    f32 sin;
    f32 cos;
    s32 answer;
    s32 done;

    func_00222518(&sin, &cos);
    switch (D_002372B9) {
    case 0:
        if (!ScriptFlagTest(0x8DF)) {
            SndFadeOutEmitters();
        }
        (*(s32 (**)(s32))0x1003A4)(D_0023A354);
        func_001BD3F0(4, 0, 1);
        MenuBuildPartyOrder();
        if ((D_002397EC & 0xF000) != 0xE000) {
            func_001A47E8();
            D_00246A74 = FieldHeapAlloc(0x8000);
            (*(s32 (**)(void *, s32, s32))0x10199C)(D_00246A74, 0, 0x8000);
            {
                u8 *p = D_00246A74;

                D_0023A3A8 = p;
                p += 0xE0;
                D_0023848C = p;
                p += 0x140;
                D_00237398 = p;
                p += 0x1800;
                D_00236E38 = p;
            }
        } else {
            D_00246A78 = FieldHeapAlloc(0x19000);
            (*(s32 (**)(void *, s32, s32))0x10199C)(D_00246A78, 0, 0x19000);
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
            func_00204AE0(D_002372C0.unkC8);
            D_0023A3A8 = 0;
        }
        (*(s32 (**)(void *, s32, s32))0x10199C)(&D_002372C0, 0, 0xC0);
        D_00246834 = 0;
        D_00246838 = 0;
        D_002372B9++;
        break;
    case 1:
        if ((D_002397EC & 0xF000) != 0xE000) {
            done = func_001BEE50();
        } else {
            done = func_001A1658();
        }
        if (done) {
            D_002372B9++;
        }
        break;
    case 2:
        if ((D_002397EC & 0xF000) != 0xE000) {
            func_001C01D8();
        }
        D_002372B9++;
        break;
    case 3:
        if (!(cos < 1.0f)) {
            D_002372B9++;
        }
        break;
    case 4:
        if ((D_002397EC & 0xF000) != 0xE000) {
            func_001A2980(1);
            done = 1;
        } else {
            done = MenuLoadResources(0x63);
        }
        if (done) {
            D_002372BA = 0;
            D_002372B9++;
        }
        break;
    case 5:
        func_001A1E50(0x10);
        if (ScriptFlagTest(0x8DF)) {
            MenuSetupShopLabels();
        }
        MenuSetupCommandLabels();
        if ((D_002397EC & 0xF000) == 0xE000) {
            MenuSetupScreenLabels();
            func_00205E10(0);
        }
        func_001ACFB8();
        (*(s32 (**)(u8 *, s32, s32))0x10199C)(D_0023A3D4, 0, 0x4000);
        done = (*(s32 (**)(u8 *))0x101784)(D_0023A3D4);
        if (D_002372BA < 0xA && done) {
            D_002372BA++;
        } else {
            D_002372BA = 0;
            D_002372B9++;
        }
        break;
    case 6:
        done = (*(s32 (**)(s32 *))0x101780)(&answer);
        if (D_002372BA < 0xA && done) {
            D_002372BA++;
        } else {
            if (answer == 0) {
                D_00246870 = 0;
            } else if (answer == 1) {
                D_00246870 = answer;
            }
            D_002372BA = 0;
            D_002372B9++;
        }
        break;
    case 7:
        done = (*(s32 (**)(void))0x101768)();
        if (D_002372BA < 0xA && done) {
            D_002372BA++;
        } else {
            D_002372BA = 0;
            D_002372B9++;
        }
        break;
    }
    if (D_002372B9 == 8) {
        D_002372B9 = 0;
        D_002372BA = 0;
        return 1;
    }
    return 0;
}
