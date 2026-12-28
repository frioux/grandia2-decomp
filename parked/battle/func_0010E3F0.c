/* Parked: score 385. The order of the stores that reset the menu's state. */
#include "common.h"

typedef struct  {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} Pad0010E3F0;
extern volatile u32 D_00108040;
extern Pad0010E3F0 D_00161808[];
extern u8 D_00164F50[];
extern s32 D_00164B28;
extern s32 D_00164B2C;
extern s32 D_00164B30;
extern f32 D_00164B38[];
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
    if (((D_00164F50[0x53D] & 0x40) && ((D_00161808[1].held & 0x202) == 0x202)) && (D_00161808[1].pressed & 8)) {
        D_00164F50[0x53D] ^= 0x80;
    }
    if (!(D_00164F50[0x53D] & 0x80)) {
        return;
    }
    if (!(D_00108040 & 0xFFFF)) {
        if (D_00161808[1].pressed & 0x400) {
            D_00108040 |= 0x1000;
            D_00164B38[3] = 0;
            D_00164B2C = 0;
            D_00164B38[0] = 0;
            D_00164B38[2] = 0;
            D_00164B38[1] = 0;
            D_00164B30 = 0;
            D_00164B28 = 0;
        }
        return;
    }
    if (D_00161808[1].pressed & 2) {
        if (D_00108040 & 0xFFFF) {
            if (!(D_00108040 & 0x10000)) {
                mode = D_00108040;
                for (shift = 0; !(mode & 0xF); shift += 4) {
                    mode >>= 4;
                }
                mode &= 0xFFFFFFF0;
                D_00164B38[3] = 0;
                D_00164B38[2] = 0;
                D_00164B38[1] = 0;
                D_00164B28 = 0;
                D_00164B30 = 0;
                D_00164B2C = 0;
                D_00164B38[0] = 0;
                D_00108040 = mode << shift;
            }
        }
    } else
        if (D_00161808[1].pressed & 0x400) {
        D_00108040 ^= 0x10000;
    }
    if (D_00108040 & 0x10000) {
        func_00128328();
        return;
    }
    if ((D_00108040 & 0xFFFF) == 0x1000) {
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
            D_00108040 += (D_00164B2C + 1) << 8;
            D_00164B38[3] = 0;
            D_00164B38[0] = 0;
            D_00164B38[2] = 0;
            D_00164B2C = 0;
            D_00164B28 = 0;
            D_00164B30 = 0;
            D_00164B38[1] = 0;
        }
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x10007, D_001663C0);
        func_0010E350(1, D_00164B2C + 9);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x30009, D_001663D0);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000A, D_001663D8);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000B, D_001663E8);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000C, D_001663F8);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x100007, D_00166408);
        ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x100008, D_00166420);
        (*((void (**)(s32 *, s32 *)) 0x1017B8))(&heap[0], &heap[1]);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x16000A, D_00166438, heap[0]);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x16000B, D_00166448, heap[1]);
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x16000C, D_00166458, (*((s32 (**)(s32)) 0x100420))(0));
        asm("");
        ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x16000D, D_00166448, (*((s32 (**)(s32)) 0x100420))(1));
        return;
    }
    switch (((s32) D_00108040) & 0xFF00) {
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
