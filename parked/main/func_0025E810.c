/* score 630: the disc keeps the released field unhoisted and names registers differently. */
#include "common.h"

typedef struct  {
    u8 pad0[4];
    u16 buttons;
    s8 rx;
    s8 ry;
    s8 lx;
    s8 ly;
    u8 pressure[8];
    u8 small;
    u8 big;
    u8 pad14[4];
    s32 present;
    u8 pad1C[4];
} Raw;
typedef struct  {
    u8 pad0[8];
    u32 held;
    u32 up;
    u32 pressed;
    u32 released;
    u16 lowRumble;
    u16 highRumble;
    s16 f1C;
    s16 f1E;
    s16 f20;
    s16 f22;
    u8 pad24[8];
    u32 previous;
    u8 pad30[4];
} State;
extern Raw D_0040D380[];
extern State D_0040D5E8[];
extern void func_0025E478(Raw *, s32);

void func_0025E810(void) {
    s32 i;
    s32 j;
    for (i = 0; i < 4; i++) {
        u32 held;
        func_0025E478(&D_0040D380[i], i);
        do {
        }
        while (0);
        if (D_0040D380[i].present == 0) {
            D_0040D380[i].ly = 0;
            D_0040D380[i].buttons = 0;
            D_0040D380[i].rx = 0;
            do {
            }
            while (0);
            D_0040D380[i].ry = 0;
            D_0040D380[i].lx = 0;
            for (j = 11; j >= 0; j--) {
                D_0040D380[i].pressure[j] = 0;
            }
        }
        held = 0;
        if (D_0040D380[i].buttons & 0x1000) {
            held = 0x10;
        }
        if (D_0040D380[i].buttons & 0x4000) {
            held |= 0x20;
        }
        if (D_0040D380[i].buttons & 0x8000) {
            held |= 0x40;
        }
        if (D_0040D380[i].buttons & 0x2000) {
            held |= 0x80;
        }
        if (D_0040D380[i].buttons & 0x10) {
            held |= 0x200;
        }
        if (D_0040D380[i].buttons & 0x80) {
            held |= 0x400;
        }
        if (D_0040D380[i].buttons & 0x40) {
            held |= 4;
        }
        if (D_0040D380[i].buttons & 0x20) {
            held |= 2;
        }
        if (D_0040D380[i].buttons & 0x800) {
            held |= 8;
        }
        if (D_0040D380[i].buttons & 4) {
            held |= 0x20000;
        }
        if (D_0040D380[i].buttons & 8) {
            held |= 0x10000;
        }
        if (D_0040D380[i].buttons & 1) {
            held |= 0x4001;
        }
        if (D_0040D380[i].buttons & 2) {
            held |= 0x8800;
        }
        if (D_0040D380[i].buttons & 0x100) {
            held |= 0x100;
        }
        if (D_0040D380[i].buttons & 0x200) {
            held |= 0x1000;
        }
        if (D_0040D380[i].buttons & 0x400) {
            held |= 0x2000;
        }
        D_0040D5E8[i].previous = D_0040D5E8[i].held;
        D_0040D5E8[i].held = held;
        D_0040D5E8[i].up = ~held;
        D_0040D5E8[i].pressed = held & (held ^ D_0040D5E8[i].previous);
        D_0040D5E8[i].lowRumble = (D_0040D380[i].big * 3) + 15;
        D_0040D5E8[i].released = D_0040D5E8[i].previous & (held ^ D_0040D5E8[i].previous);
        if (D_0040D5E8[i].lowRumble >= 0x100) {
            D_0040D5E8[i].lowRumble = 0xFF;
        }
        D_0040D5E8[i].highRumble = (D_0040D380[i].small * 3) + 15;
        if (D_0040D5E8[i].highRumble >= 0x100) {
            D_0040D5E8[i].highRumble = 0xFF;
        }
        D_0040D5E8[i].f1C = D_0040D380[i].lx;
        D_0040D5E8[i].f1E = D_0040D380[i].ly;
        D_0040D5E8[i].f20 = D_0040D380[i].rx;
        D_0040D5E8[i].f22 = D_0040D380[i].ry;
    }
}
