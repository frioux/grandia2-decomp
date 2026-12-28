#include "common.h"
#include "slots.h"

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad00110C30;

extern Pad00110C30 D_00161808[];
extern s32 D_00164B2C;
extern s32 D_00164B30;
extern void func_0010E350(s32, s32);

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)
#define NUMBER ((s32 (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)
typedef struct {
    u32 b0 : 8, b1 : 8, b2 : 8, b3 : 8;
    u32 b4 : 8, b5 : 8, b6 : 8, b7 : 8;
} Flags00130F78;

extern Flags00130F78 D_16F328[];
extern char D_00167EB0[];
extern char D_00167EB8[];
extern char D_00167EC0[];
extern char D_00167ED0[];
extern char D_00167ED8[];
extern char D_00167EE0[];
extern char D_00167EE8[];

/* The debug menu's page for editing the battle's flags a byte at a time. */
void func_00130F78(void) {
    f32 step;

    if (D_00161808[1].pressed & 0x10) {
        if (--D_00164B2C < 0) {
            D_00164B2C = 8;
        }
    } else if (D_00161808[1].pressed & 0x20) {
        if (++D_00164B2C >= 9) {
            D_00164B2C = 0;
        }
    } else if (D_00161808[1].pressed & 0xC0) {
        step = 1.0f;
        if (D_00161808[1].held & 4) {
            step = 16.0f;
        }
        if (D_00161808[1].pressed & 0x40) {
            step = -step;
        }
        switch (D_00164B2C) {
        case 0:
            if (step < 0.0f) {
                if (--D_00164B30 < 0) {
                    D_00164B30 = 0x3F;
                }
            } else {
                if (++D_00164B30 >= 0x40) {
                    D_00164B30 = 0;
                }
            }
            break;
        case 1:
            D_16F328[D_00164B30].b3 += (s32)step;
            break;
        case 2:
            D_16F328[D_00164B30].b2 += (s32)step;
            break;
        case 3:
            D_16F328[D_00164B30].b1 += (s32)step;
            break;
        case 4:
            D_16F328[D_00164B30].b0 += (s32)step;
            break;
        case 5:
            D_16F328[D_00164B30].b7 += (s32)step;
            break;
        case 6:
            D_16F328[D_00164B30].b6 += (s32)step;
            break;
        case 7:
            D_16F328[D_00164B30].b5 += (s32)step;
            break;
        case 8:
            D_16F328[D_00164B30].b4 += (s32)step;
            break;
        }
    }
    PRINT(0x10007, D_00167EB0);
    func_0010E350(1, D_00164B2C + 9);
    PRINT(0x30009, D_00167EB8, D_00164B30);
    PRINT(0x3000A, D_00167EC0);
    PRINT(0x9000B, D_00167ED0);
    PRINT(0x9000C, D_00167ED8);
    PRINT(0x9000D, D_00167EE0);
    PRINT(0x3000E, D_00167EE8);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x9000F, D_00167ED0);
    PRINT(0x90010, D_00167ED8);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x90011, D_00167EE0);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000A, D_16F328[D_00164B30].b3, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000B, D_16F328[D_00164B30].b2, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000C, D_16F328[D_00164B30].b1, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000D, D_16F328[D_00164B30].b0, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000E, D_16F328[D_00164B30].b7, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000F, D_16F328[D_00164B30].b6, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE0010, D_16F328[D_00164B30].b5, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE0011, D_16F328[D_00164B30].b4, 2);
}
