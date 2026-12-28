/* Parked: score 385. The order of the stores that reset the menu's state. */
#include "common.h"
#include "slots.h"

typedef struct  {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad0010E3F0;
extern volatile u32 btlFlags;
extern Pad0010E3F0 btlPads[];
extern u8 btlOptions[];
extern s32 btlDebugItem;
extern s32 btlDebugCursor;
extern s32 btlDebugUnit;
extern f32 btlDebugColumn[];
extern char D_001663C0[];
extern char D_001663D0[];
extern char D_001663D8[];
extern char D_001663E8[];
extern char D_001663F8[];
extern char D_00166408[];
extern char D_00166420[];
extern char D_00166438[];
extern char D_00166448[];
extern char D_00166458[];
extern void func_0010E350(s32, s32);
extern void func_00110C30(void);
extern void func_00111BD8(void);
extern void func_00113DB8(void);
extern void func_00113F58(void);
extern void func_00128328(void);

void func_0010E3F0(void) {
    s32 heap[2];
    s32 mode;
    s32 shift;
    if (((btlOptions[0x53D] & 0x40) && ((btlPads[1].held & 0x202) == 0x202)) && (btlPads[1].pressed & 8)) {
        btlOptions[0x53D] ^= 0x80;
    }
    if (!(btlOptions[0x53D] & 0x80)) {
        return;
    }
    if (!(btlFlags & 0xFFFF)) {
        if (btlPads[1].pressed & 0x400) {
            btlFlags |= 0x1000;
            btlDebugColumn[3] = 0;
            btlDebugCursor = 0;
            btlDebugColumn[0] = 0;
            btlDebugColumn[2] = 0;
            btlDebugColumn[1] = 0;
            btlDebugUnit = 0;
            btlDebugItem = 0;
        }
        return;
    }
    if (btlPads[1].pressed & 2) {
        if (btlFlags & 0xFFFF) {
            if (!(btlFlags & 0x10000)) {
                mode = btlFlags;
                for (shift = 0; !(mode & 0xF); shift += 4) {
                    mode >>= 4;
                }
                mode &= 0xFFFFFFF0;
                btlDebugColumn[3] = 0;
                btlDebugColumn[2] = 0;
                btlDebugColumn[1] = 0;
                btlDebugItem = 0;
                btlDebugUnit = 0;
                btlDebugCursor = 0;
                btlDebugColumn[0] = 0;
                btlFlags = mode << shift;
            }
        }
    } else
        if (btlPads[1].pressed & 0x400) {
        btlFlags ^= 0x10000;
    }
    if (btlFlags & 0x10000) {
        func_00128328();
        return;
    }
    if ((btlFlags & 0xFFFF) == 0x1000) {
        if (btlPads[1].pressed & 0x10) {
            if ((--btlDebugCursor) < 0) {
                btlDebugCursor = 3;
            }
        } else
            if (btlPads[1].pressed & 0x20) {
            if ((++btlDebugCursor) >= 4) {
                btlDebugCursor = 0;
            }
        }
        if (btlPads[1].pressed & 4) {
            btlFlags += (btlDebugCursor + 1) << 8;
            btlDebugColumn[3] = 0;
            btlDebugColumn[0] = 0;
            btlDebugColumn[2] = 0;
            btlDebugCursor = 0;
            btlDebugItem = 0;
            btlDebugUnit = 0;
            btlDebugColumn[1] = 0;
        }
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x10007, D_001663C0);
        func_0010E350(1, btlDebugCursor + 9);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x30009, D_001663D0);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000A, D_001663D8);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000B, D_001663E8);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000C, D_001663F8);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x100007, D_00166408);
        ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x100008, D_00166420);
        func_0025F2C8(&heap[0], &heap[1]);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x16000A, D_00166438, heap[0]);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x16000B, D_00166448, heap[1]);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x16000C, D_00166458, func_00256D48(0));
        asm("");
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x16000D, D_00166448, func_00256D48(1));
        return;
    }
    switch (((s32) btlFlags) & 0xFF00) {
        case 0x1100:
            func_00110C30();
            break;
        case 0x1200:
            func_00111BD8();
            break;
        case 0x1300:
            func_00113DB8();
            break;
        case 0x1400:
            func_00113F58();
            break;
    }
}
