#include "common.h"
#include "slots.h"

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad00110C30;

extern volatile u32 D_00108040;
extern Pad00110C30 D_00161808[];
extern s32 D_00164B28;
extern s32 D_00164B2C;
extern s32 D_00164B30;
extern char D_00166930[];
extern char D_00166940[];
extern char D_00166950[];
extern char D_00166960[];
extern char D_00166970[];
extern char D_00166978[];
extern char D_00166980[];
extern void func_00128328(void);
extern void func_00123770(void);
extern void func_00129168(void);
extern void func_00110F20(void);
extern void func_00130F78(void);
extern void func_00111550(void);
extern void func_0010E350(s32, s32);

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)

/* The first page of the debug menu. */
void func_00110C30(void) {
    switch ((s32)D_00108040 & 0xFFF0) {
    case 0x1110:
        func_00128328();
        return;
    case 0x1120:
        func_00123770();
        return;
    case 0x1130:
        func_00129168();
        return;
    case 0x1140:
        func_00110F20();
        return;
    case 0x1150:
        func_00130F78();
        return;
    case 0x1160:
        func_00111550();
        return;
    }
    if (D_00161808[1].pressed & 0x10) {
        if (--D_00164B2C < 0) {
            D_00164B2C = 5;
        }
    } else if (D_00161808[1].pressed & 0x20) {
        if (++D_00164B2C >= 6) {
            D_00164B2C = 0;
        }
    }
    if (D_00161808[1].pressed & 4) {
        switch (D_00164B2C) {
        case 0:
            D_00164B28 = 0;
            D_00164B30 = 0;
            D_00108040 |= 0x1110;
            D_00164B2C = 0;
            break;
        case 1:
            D_00164B28 = 0;
            D_00164B30 = 0;
            D_00108040 |= 0x1120;
            D_00164B2C = 0;
            break;
        case 2:
            D_00164B28 = 0;
            D_00164B30 = 0;
            D_00108040 |= 0x1130;
            D_00164B2C = 0;
            break;
        case 3:
            D_00164B28 = 0;
            D_00164B30 = 0;
            D_00108040 |= 0x1140;
            D_00164B2C = 0;
            break;
        case 4:
            D_00164B28 = 0;
            D_00164B30 = 0;
            D_00108040 |= 0x1150;
            D_00164B2C = 0;
            break;
        case 5:
            D_00164B28 = 0;
            D_00164B30 = 0;
            D_00108040 |= 0x1160;
            D_00164B2C = 0;
            break;
        }
    }
    PRINT(0x10007, D_00166930);
    func_0010E350(1, D_00164B2C + 9);
    PRINT(0x30009, D_00166940);
    PRINT(0x3000A, D_00166950);
    PRINT(0x3000B, D_00166960);
    PRINT(0x3000C, D_00166970);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000D, D_00166978);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x3000E, D_00166980);
}
