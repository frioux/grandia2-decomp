#include "common.h"
#include "slots.h"

void func_00113F48(void) {
}

void func_00113F50(void) {
}

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad00113F58;

extern volatile u32 D_00108040;
extern Pad00113F58 D_00161808[];
extern s32 btlStartMode;
extern s32 D_00164B28;
extern s32 D_00164B2C;
extern s32 D_00164B30;
extern char D_00167250[];
extern char D_00167260[];
extern char D_00167270[];
extern char D_00167280[];
extern char D_00167290[];
extern char D_00167298[];
extern char D_001672A8[];
extern char D_001672B8[];
extern char D_001672C8[];
extern char D_001672E0[];
extern char D_001672F0[];
extern void DebugDisplayPage(void);
extern void func_00114880(void);
extern void func_00114390(void);
extern void func_0010E350(s32, s32);
extern void func_0010E3A8(s16, s32, s32);

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)

/* The debug menu's page of switches. */
void func_00113F58(void) {
    switch ((s32)D_00108040 & 0xFFF0) {
        case 0x1410:
            DebugDisplayPage();
            return;
        case 0x1420:
            func_00114880();
            return;
        case 0x1430:
            func_00114390();
            return;
    }
    if (D_00161808[1].pressed & 0x10) {
        if (--D_00164B2C < 0) {
            D_00164B2C = 8;
        }
    } else if (D_00161808[1].pressed & 0x20) {
        if (++D_00164B2C >= 9) {
            D_00164B2C = 0;
        }
    } else if (D_00161808[1].pressed & 0xC0) {
        switch (D_00164B2C) {
            case 0:
                D_00108040 ^= 0x200000;
                break;
            case 1:
                D_00108040 ^= 0x40000;
                break;
            case 2:
                if (btlStartMode == 0) {
                    D_00108040 ^= 0x20000;
                }
                break;
            case 3:
                D_00108040 ^= 0x100000;
                break;
            case 4:
                D_00108040 ^= 0x400000;
                break;
            case 5:
                D_00108040 ^= 0x800000;
                break;
        }
    }
    if (D_00161808[1].pressed & 4) {
        switch (D_00164B2C) {
            case 0:
                D_00108040 ^= 0x200000;
                break;
            case 1:
                D_00108040 ^= 0x40000;
                break;
            case 2:
                if (btlStartMode == 0) {
                    D_00108040 ^= 0x20000;
                }
                break;
            case 3:
                D_00108040 ^= 0x100000;
                break;
            case 4:
                D_00108040 ^= 0x400000;
                break;
            case 5:
                D_00108040 ^= 0x800000;
                break;
            case 6:
                D_00164B28 = 0;
                D_00164B30 = 0;
                D_00108040 |= 0x1410;
                D_00164B2C = 0;
                break;
            case 7:
                D_00164B28 = 0;
                D_00164B30 = 0;
                D_00108040 |= 0x1420;
                D_00164B2C = 0;
                break;
            case 8:
                D_00164B28 = 0;
                D_00164B30 = 0;
                D_00108040 |= 0x1430;
                D_00164B2C = 0;
                break;
        }
    }
    PRINT(0x10007, D_00167250);
    func_0010E350(1, D_00164B2C + 9);
    if (D_00108040 & 0x200000) {
        PRINT(0x30009, D_00167260);
    } else {
        PRINT(0x30009, D_00167270);
    }
    PRINT(0x3000A, D_00167280);
    func_0010E3A8(0xC, 0xA, D_00108040 & 0x40000);
    PRINT(0x3000B, D_00167290);
    func_0010E3A8(0xB, 0xB, D_00108040 & 0x20000);
    PRINT(0x3000C, D_00167298);
    func_0010E3A8(0x11, 0xC, ((s32)D_00108040 >> 20 ^ 1) & 1);
    PRINT(0x3000D, D_001672A8);
    func_0010E3A8(0xC, 0xD, D_00108040 & 0x400000);
    PRINT(0x3000E, D_001672B8);
    func_0010E3A8(0xC, 0xE, D_00108040 & 0x800000);
    PRINT(0x3000F, D_001672C8);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x30010, D_001672E0);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x30011, D_001672F0);
}
