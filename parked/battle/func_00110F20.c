/* Parked: score 260. The three settings at D_00161AA0 get their address registers in another order. */
#include "common.h"
#include "slots.h"

typedef struct  {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad00110F20;
typedef struct  {
    u8 b : 8, g : 8, r : 8, a : 8;
} Color00110F20;
typedef struct  {
    u8 pad0[0x2C];
    f32 level;
    u8 pad30[0xC];
    u32 colour[3];
    u32 unk48;
} View00110F20;
extern Pad00110F20 btlPads[];
extern s32 btlDebugCursor;
extern Color00110F20 D_00161AA0;
extern f32 D_00161AA4;
extern f32 D_00161AA8;
extern View00110F20 D_001655E8;
extern s32 D_001618A0[];
extern f32 D_00165720;
extern s32 D_0016189C;
extern char D_001669A8[];
extern char D_001669B0[];
extern char D_001669C0[];
extern char D_001669D0[];
extern char D_001669E0[];
extern char D_001669F0[];
extern char D_00166A00[];
extern char D_00166A10[];
extern char D_00166A18[];
extern char D_00166A20[];
extern char D_00166A28[];
extern char D_00166A30[];
extern f32 func_00125A78(void);
extern void func_0010E350(s32, s32);

void func_00110F20(void) {
    f32 step;
    if (btlPads[1].pressed & 0x10) {
        if ((--btlDebugCursor) < 0) {
            btlDebugCursor = 9;
        }
    } else
        if (btlPads[1].pressed & 0x20) {
        if ((++btlDebugCursor) >= 10) {
            btlDebugCursor = 0;
        }
    } else
        if (btlPads[1].pressed & 0xC0) {
        step = 1.0f;
        if (btlPads[1].held & 4) {
            step = 10.0f;
            if (((u32) (btlDebugCursor - 3)) >= 3) {
                step = 16.0f;
            }
        }
        if (btlPads[1].pressed & 0x40) {
            step = -step;
        }
        switch (btlDebugCursor) {
            case 0:
                D_00161AA0.r += (s32) step;
                break;
            case 1:
                D_00161AA0.g += (s32) step;
                break;
            case 2:
                D_00161AA0.b += (s32) step;
                break;
            case 3:
                D_00161AA4 += step * 100.0f;
                break;
            case 4:
                D_00161AA8 += step * 100.0f;
                break;
            case 5:
                D_001655E8.level += step * 0.01f;
                if (1.0f < D_001655E8.level) {
                D_001655E8.level = 1.0f;
            }
                if (D_001655E8.level < 0.0f) {
                D_001655E8.level = 0.0f;
            }
                break;
            case 6:
                D_001655E8.colour[0] = (D_001655E8.colour[0] + ((s32) (step * 16777216.0f))) & 0xFF000000;
                break;
            case 7:
                D_001655E8.colour[1] = (D_001655E8.colour[1] + ((s32) (step * 65536.0f))) & 0xFF0000;
                break;
            case 8:
                D_001655E8.colour[2] = (D_001655E8.colour[2] + ((s32) (step * 256.0f))) & 0xFF00;
                break;
            case 9:
                D_001655E8.unk48 = (D_001655E8.unk48 + ((s32) step)) & 0xFF;
                break;
        }
        if (btlDebugCursor < 5) {
            func_002590D8(D_001618A0, D_00161AA4 * func_00125A78(), (D_00161AA8 - D_00165720) + (D_00165720 * func_00125A78()));
            D_0016189C = 1;
        }
    }
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x10007, D_001669A8);
    if (btlDebugCursor < 6) {
        func_0010E350(1, btlDebugCursor + 9);
    } else {
        func_0010E350(0x15, btlDebugCursor + 4);
    }
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x30009, D_001669B0);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000A, D_001669C0);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000B, D_001669D0);
    ((void (*)(s32, s32, s32)) (*((s32 *) 0x100828)))(0xC0009, D_00161AA0.r, 2);
    ((s32 (*)(s32, s32, s32)) (*((s32 *) 0x100828)))(0xC000A, D_00161AA0.g, 2);
    ((s32 (*)(s32, s32, s32)) (*((s32 *) 0x100828)))(0xC000B, D_00161AA0.b, 2);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000C, D_001669E0, D_00161AA4);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000D, D_001669F0, D_00161AA8);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000E, D_00166A00, D_001655E8.level);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x170009, D_00166A10);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x17000A, D_00166A18);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x17000B, D_00166A20);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x17000C, D_00166A28);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x17000D, D_00166A30);
    ((s32 (*)(s32, s32, s32)) (*((s32 *) 0x100828)))(0x20000A, D_001655E8.colour[0] >> 24, 2);
    ((void (*)(s32, s32, s32)) (*((s32 *) 0x100828)))(0x20000B, D_001655E8.colour[1] >> 16, 2);
    ((s32 (*)(s32, s32, s32)) (*((s32 *) 0x100828)))(0x20000C, D_001655E8.colour[2] >> 8, 2);
    ((void (*)(s32, s32, s32)) (*((s32 *) 0x100828)))(0x20000D, D_001655E8.unk48, 2);
}
