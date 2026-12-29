/* Parked: score 640. The high halves of the string addresses get each other's registers. */
#include "common.h"
#include "battle.h"
#include "slots.h"

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[8];
} PadSoundTest;

typedef struct {
    s32 digit;
    s32 sound;              /* +0x4 */
    s32 stream;             /* +0x8 */
} PickSoundTest;

typedef struct {
    s32 a : 8;
    s32 b : 8;
    s32 c : 8;
    s32 d : 8;
    s32 sound;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} StatusSoundTest;

extern PadSoundTest btlPads[];
extern s32 btlDebugCursor;
extern PickSoundTest btlDebugColumn;
extern char D_00166540[];
extern char D_00166550[];
extern char D_00166558[];
extern char D_00166568[];
extern char D_00166578[];
extern char D_00166588[];
extern char D_00166598[];
extern char D_001665A8[];
extern char D_001665B8[];
extern char D_001665C8[];
extern char D_001665D8[];
extern void DbgBtlPrintCursor(s32, s32);
extern void MusicPlayStream(s32 sound);

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)

/* The debug screen that plays sounds and streams by number. */
void SoundTest(void) {
    StatusSoundTest status;
    s32 number;
    s32 weight;
    s32 i;
    s32 line;

    if (btlDebugCursor >= 0x100) {
        number = !(btlDebugCursor & 0xFF) ? btlDebugColumn.sound : btlDebugColumn.stream;
        if (btlPads[1].pressed & 0x10) {
            weight = 1;
            for (i = btlDebugColumn.digit; i > 0; i--) {
                weight *= 10;
            }
            number += weight;
            while (number >= 10000) {
                number -= 10000;
            }
        } else if (btlPads[1].pressed & 0x20) {
            weight = 1;
            for (i = btlDebugColumn.digit; i > 0; i--) {
                weight *= 10;
            }
            number -= weight;
            while (number < 0) {
                number += 10000;
            }
        } else if (btlPads[1].pressed & 0x40) {
            if (++btlDebugColumn.digit >= 4) {
                btlDebugCursor -= 0x100;
            }
        } else if (btlPads[1].pressed & 0x80) {
            if (--btlDebugColumn.digit < 0) {
                btlDebugColumn.digit = 0;
            }
        }
        if (!*(u8 *)&btlDebugCursor) {
            btlDebugColumn.sound = number;
        } else {
            btlDebugColumn.stream = number;
        }
    } else {
        if (btlPads[1].pressed & 0x10) {
            if (--btlDebugCursor < 0) {
                btlDebugCursor = 3;
            }
        } else if (btlPads[1].pressed & 0x20) {
            if (++btlDebugCursor >= 4) {
                btlDebugCursor = 0;
            }
        } else if (btlPads[1].pressed & 0x80) {
            if (btlDebugCursor == 0 || btlDebugCursor == 2) {
                btlDebugCursor += 0x100;
                btlDebugColumn.digit = 3;
            }
        }
    }
    if (btlPads[1].pressed & 4) {
        switch (*(u8 *)&btlDebugCursor) {
        case 0:
            mSdStop(0x7F);
            *(s32 *)&status = 0x7F;
            status.sound = btlDebugColumn.sound;
            status.unk8 = 0;
            status.unkC = 0;
            status.unk10 = 0;
            if (!((s32 (*)(void *)) *(s32 *)sdPlaySlot)(&status)) {
                break;
            }
        case 1:
            mSdStop(0x7F);
            break;
        case 2:
            MusicPlayStream(btlDebugColumn.stream);
            break;
        case 3:
            mSdStop(0x7E);
            break;
        }
    }
    PRINT(0x10007, D_00166540);
    line = (u8)btlDebugCursor;
    if (line < 2) {
        DbgBtlPrintCursor(1, line + 9);
    } else {
        DbgBtlPrintCursor(1, line + 0xE);
    }
    if (btlDebugCursor == 0x100) {
        ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(((0x10 - btlDebugColumn.digit) << 16) | 0xA, D_00166550);
    } else if (btlDebugCursor == 0x102) {
        ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(((0x10 - btlDebugColumn.digit) << 16) | 0x11, D_00166550);
    }
    PRINT(0x30009, D_00166558, btlDebugColumn.sound);
    PRINT(0x3000A, D_00166568);
    PRINT(0x30010, D_00166578, btlDebugColumn.stream);
    PRINT(0x30011, D_00166568);
    mSdGetStatus(0x7F, &status);
    PRINT(0x180009, D_00166588, status.sound);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x18000A, D_00166598, status.unk8);
    PRINT(0x18000B, D_001665A8, status.a);
    PRINT(0x18000C, D_001665B8, status.b);
    PRINT(0x18000D, D_001665C8, status.c);
    PRINT(0x18000E, D_001665D8, status.d);
    mSdGetStatus(0x7E, &status);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x180010, D_00166588, status.sound);
    PRINT(0x180011, D_00166598, status.unk8);
    ((void (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)(0x180012, D_001665A8, status.a);
    PRINT(0x180013, D_001665B8, status.b);
    PRINT(0x180014, D_001665C8, status.c);
    PRINT(0x180015, D_001665D8, status.d);
}
