/* Parked: score 10. The switch loads the low half of D_00108040; the disc masks the whole word. */
#include "common.h"

typedef struct  {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad00114390;
extern volatile u32 D_00108040;
extern Pad00114390 D_00161808[];
extern s32 D_00164B28;
extern s32 D_00164B2C;
extern s32 D_00164B30;
extern char D_00167348[];
extern char D_00167358[];
extern char D_00167368[];
extern char D_00167378[];
extern char D_00167388[];
extern void func_00115C18(void);
extern void func_001151D0(void);
extern void SoundTest(void);
extern void func_001145E8(void);
extern void func_0010E350(s32, s32);

void func_00114390(void) {
    s32 mode;
    switch (((s32) D_00108040) & 0xFFFF) {
        case 0x1431:
            func_00115C18();
            return;
        case 0x1432:
            func_001151D0();
            return;
        case 0x1433:
            SoundTest();
            return;
        case 0x1434:
            func_001145E8();
            return;
    }
    if (D_00161808[1].pressed & 0x10) {
        if ((--D_00164B2C) < 0) {
            D_00164B2C = 3;
        }
    } else
        if (D_00161808[1].pressed & 0x20) {
        if ((++D_00164B2C) >= 4) {
            D_00164B2C = 0;
        }
    }
    if (D_00161808[1].pressed & 4) {
        switch (D_00164B2C) {
            case 0:
                D_00164B28 = 0;
                D_00164B30 = 0;
                D_00108040 |= 0x1431;
                D_00164B2C = 0;
                break;
            case 1:
                D_00164B28 = 0;
                D_00164B30 = 0;
                D_00108040 |= 0x1432;
                D_00164B2C = 0;
                break;
            case 2:
                D_00164B28 = 0;
                D_00164B30 = 0;
                D_00108040 |= 0x1433;
                D_00164B2C = 0;
                break;
            case 3:
                D_00108040 |= 0x1434;
                break;
        }
    }
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x10007, D_00167348);
    func_0010E350(1, D_00164B2C + 9);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x30009, D_00167358);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000A, D_00167368);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000B, D_00167378);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000C, D_00167388);
}
