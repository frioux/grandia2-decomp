/* Parked: score 180. The address registers of the three fog settings, in the order gcse hashes their names: it matches
   when btlFogColor is called btlFogRgb. */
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
extern Color00110F20 btlFogColor;
extern f32 btlFogNear;
extern f32 btlFogFar;
extern View00110F20 envStageParam;
extern s32 btlFogTable[];
extern f32 D_00165720;
extern s32 btlFogPending;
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
extern f32 BtlCamFovScale(void);
extern void DbgBtlPrintCursor(s32, s32);

void DebugEnvPage(void) {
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
                btlFogColor.r += (s32) step;
                break;
            case 1:
                btlFogColor.g += (s32) step;
                break;
            case 2:
                btlFogColor.b += (s32) step;
                break;
            case 3:
                btlFogNear += step * 100.0f;
                break;
            case 4:
                btlFogFar += step * 100.0f;
                break;
            case 5:
                envStageParam.level += step * 0.01f;
                if (1.0f < envStageParam.level) {
                envStageParam.level = 1.0f;
            }
                if (envStageParam.level < 0.0f) {
                envStageParam.level = 0.0f;
            }
                break;
            case 6:
                envStageParam.colour[0] = (envStageParam.colour[0] + ((s32) (step * 16777216.0f))) & 0xFF000000;
                break;
            case 7:
                envStageParam.colour[1] = (envStageParam.colour[1] + ((s32) (step * 65536.0f))) & 0xFF0000;
                break;
            case 8:
                envStageParam.colour[2] = (envStageParam.colour[2] + ((s32) (step * 256.0f))) & 0xFF00;
                break;
            case 9:
                envStageParam.unk48 = (envStageParam.unk48 + ((s32) step)) & 0xFF;
                break;
        }
        if (btlDebugCursor < 5) {
            func_002590D8(btlFogTable, btlFogNear * BtlCamFovScale(), (btlFogFar - D_00165720) + (D_00165720 * BtlCamFovScale()));
            btlFogPending = 1;
        }
    }
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x10007, D_001669A8);
    if (btlDebugCursor < 6) {
        DbgBtlPrintCursor(1, btlDebugCursor + 9);
    } else {
        DbgBtlPrintCursor(0x15, btlDebugCursor + 4);
    }
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x30009, D_001669B0);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000A, D_001669C0);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000B, D_001669D0);
    ((void (*)(s32, s32, s32)) (*((s32 *) 0x100828)))(0xC0009, btlFogColor.r, 2);
    ((s32 (*)(s32, s32, s32)) (*((s32 *) 0x100828)))(0xC000A, btlFogColor.g, 2);
    ((s32 (*)(s32, s32, s32)) (*((s32 *) 0x100828)))(0xC000B, btlFogColor.b, 2);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000C, D_001669E0, btlFogNear);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000D, D_001669F0, btlFogFar);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x3000E, D_00166A00, envStageParam.level);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x170009, D_00166A10);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x17000A, D_00166A18);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x17000B, D_00166A20);
    ((s32 (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x17000C, D_00166A28);
    ((void (*)(s32, const char *, ...)) (*((s32 *) 0x100810)))(0x17000D, D_00166A30);
    ((s32 (*)(s32, s32, s32)) (*((s32 *) 0x100828)))(0x20000A, envStageParam.colour[0] >> 24, 2);
    ((void (*)(s32, s32, s32)) (*((s32 *) 0x100828)))(0x20000B, envStageParam.colour[1] >> 16, 2);
    ((s32 (*)(s32, s32, s32)) (*((s32 *) 0x100828)))(0x20000C, envStageParam.colour[2] >> 8, 2);
    ((void (*)(s32, s32, s32)) (*((s32 *) 0x100828)))(0x20000D, envStageParam.unk48, 2);
}
