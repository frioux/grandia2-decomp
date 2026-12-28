/* Parked: score 607. The high half of D_001655D0 is kept in two registers, which makes the frame 16 bytes bigger. */
#include "common.h"

typedef struct  {
    s32 count;
    s32 kind;
    s32 pace;
} Setup00111550;
extern s32 btlDebugCursor;
extern u32 D_0016184C;
extern Setup00111550 D_001655C8;

typedef struct  {
    s32 mode;
    s32 unk4;
    u8 enemies[4];
    u8 allies[8];
} Test00111550;
extern Test00111550 D_001655D0;
extern u8 D_001655DC[];
extern u8 D_001655D8[];
extern s32 D_001656E0;
extern char *D_001657F8[];
extern char *D_00165820[];
extern char D_00166A68[];
extern char D_00166A78[];
extern char D_00166A90[];
extern char D_00166A98[];
extern char D_00166AA8[];
extern char D_00166AB8[];
extern char D_00166AC8[];
extern char D_00166AD0[];
extern char D_00166AE0[];
extern char D_00166AE8[];
extern void func_0010E350(s32, s32);

s32 func_00111550(void) {
    u8 *value;
    s32 i;
    value = (btlDebugCursor < 8) ? (&D_001655DC[btlDebugCursor]) : (((u8 *) (&D_001655D0)) + btlDebugCursor);
    if (D_0016184C & 0x10) {
        if ((--btlDebugCursor) < 0) {
            btlDebugCursor = 15;
        }
    } else
        if (D_0016184C & 0x20) {
        if ((++btlDebugCursor) >= 16) {
            btlDebugCursor = 0;
        }
    } else
        if (D_0016184C & 0x40) {
        if (btlDebugCursor < 8) {
            do {
                if ((*value) == 0) {
                    *value = 0xC2;
                } else {
                    *value -= 1;
                }
            }
            while (D_00165820[*value] == 0);
        } else
            if (btlDebugCursor < 12) {
            do {
                if ((*value) == 0) {
                    *value = 9;
                } else {
                    *value -= 1;
                }
            }
            while (D_001657F8[*value] == 0);
        } else
            if (btlDebugCursor == 12) {
            if (D_001655C8.pace <= 0) {
                D_001655C8.pace = 2;
            } else {
                do {
                }
                while (0);
                D_001655C8.pace -= 1;
            }
        } else
            if (btlDebugCursor == 13) {
            if (D_001655C8.count < 2) {
                D_001655C8.count = 0x7F;
            } else {
                D_001655C8.count -= 1;
            }
        } else
            if (btlDebugCursor == 14) {
            if (D_001655C8.kind <= 0) {
                D_001655C8.kind = 7;
            } else {
                D_001655C8.kind -= 1;
            }
        } else {
            D_001656E0 ^= 1;
        }
    } else
        if (D_0016184C & 0x80) {
        if (btlDebugCursor < 8) {
            do {
                if ((*value) == 0xC2) {
                    *value = 0;
                } else {
                    *value += 1;
                }
            }
            while (D_00165820[*value] == 0);
        } else
            if (btlDebugCursor < 12) {
            do {
                if ((*value) == 9) {
                    *value = 0;
                } else {
                    *value += 1;
                }
            }
            while (D_001657F8[*value] == 0);
        } else
            if (btlDebugCursor == 12) {
            if (D_001655C8.pace >= 2) {
                D_001655C8.pace = 0;
            } else {
                D_001655C8.pace += 1;
            }
        } else
            if (btlDebugCursor == 13) {
            if (D_001655C8.count >= 0x80) {
                D_001655C8.count = 1;
            } else {
                D_001655C8.count += 1;
            }
        } else
            if (btlDebugCursor == 14) {
            if (D_001655C8.kind >= 7) {
                D_001655C8.kind = 0;
            } else {
                D_001655C8.kind += 1;
            }
        } else {
            D_001656E0 ^= 1;
        }
    }
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x10007, D_00166A68);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x30009, D_00166A78);
    if (btlDebugCursor < 8) {
        func_0010E350(1, btlDebugCursor + 10);
    } else
        if (btlDebugCursor < 12) {
        func_0010E350(13, btlDebugCursor + 2);
    } else
        if (btlDebugCursor == 12) {
        func_0010E350(13, 15);
    } else {
        func_0010E350(13, btlDebugCursor + 4);
    }
    value = D_001655DC;
    for (i = 0; i < 8; i++) {
        ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((i + 10) | 0x30000, D_00166A90, i, D_00165820[*(value++)]);
    }
    value = D_001655DC - 4;
    for (i = 0; i < 4; i++) {
        ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))((i + 10) | 0xF0000, D_00166A90, i, D_001657F8[*(value++)]);
    }
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0xF000F, D_00166A98);
    switch (D_001655D0.mode) {
        case 0:
            ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x100010, D_00166AA8);
            break;
        case 1:
            ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x100010, D_00166AB8);
            break;
        case 2:
            ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x100010, D_00166AC8);
            break;
    }
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0xF0011, D_00166AD0, D_001655C8.count);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0xF0012, D_00166AE0, D_001655C8.kind);
    return ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0xF0013, D_00166AE8, D_001656E0);
}
