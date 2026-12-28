#include "common.h"
#include "slots.h"

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad00110C30;

extern Pad00110C30 btlPads[];
extern s32 btlDebugCursor;
extern s32 btlDebugUnit;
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

    if (btlPads[1].pressed & 0x10) {
        if (--btlDebugCursor < 0) {
            btlDebugCursor = 8;
        }
    } else if (btlPads[1].pressed & 0x20) {
        if (++btlDebugCursor >= 9) {
            btlDebugCursor = 0;
        }
    } else if (btlPads[1].pressed & 0xC0) {
        step = 1.0f;
        if (btlPads[1].held & 4) {
            step = 16.0f;
        }
        if (btlPads[1].pressed & 0x40) {
            step = -step;
        }
        switch (btlDebugCursor) {
        case 0:
            if (step < 0.0f) {
                if (--btlDebugUnit < 0) {
                    btlDebugUnit = 0x3F;
                }
            } else {
                if (++btlDebugUnit >= 0x40) {
                    btlDebugUnit = 0;
                }
            }
            break;
        case 1:
            D_16F328[btlDebugUnit].b3 += (s32)step;
            break;
        case 2:
            D_16F328[btlDebugUnit].b2 += (s32)step;
            break;
        case 3:
            D_16F328[btlDebugUnit].b1 += (s32)step;
            break;
        case 4:
            D_16F328[btlDebugUnit].b0 += (s32)step;
            break;
        case 5:
            D_16F328[btlDebugUnit].b7 += (s32)step;
            break;
        case 6:
            D_16F328[btlDebugUnit].b6 += (s32)step;
            break;
        case 7:
            D_16F328[btlDebugUnit].b5 += (s32)step;
            break;
        case 8:
            D_16F328[btlDebugUnit].b4 += (s32)step;
            break;
        }
    }
    PRINT(0x10007, D_00167EB0);
    func_0010E350(1, btlDebugCursor + 9);
    PRINT(0x30009, D_00167EB8, btlDebugUnit);
    PRINT(0x3000A, D_00167EC0);
    PRINT(0x9000B, D_00167ED0);
    PRINT(0x9000C, D_00167ED8);
    PRINT(0x9000D, D_00167EE0);
    PRINT(0x3000E, D_00167EE8);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x9000F, D_00167ED0);
    PRINT(0x90010, D_00167ED8);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x90011, D_00167EE0);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000A, D_16F328[btlDebugUnit].b3, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000B, D_16F328[btlDebugUnit].b2, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000C, D_16F328[btlDebugUnit].b1, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000D, D_16F328[btlDebugUnit].b0, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000E, D_16F328[btlDebugUnit].b7, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE000F, D_16F328[btlDebugUnit].b6, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE0010, D_16F328[btlDebugUnit].b5, 2);
    ((void (*)(s32, s32, s32)) *(s32 *)njPrintHSlot)(0xE0011, D_16F328[btlDebugUnit].b4, 2);
}
