#include "common.h"
#include "field_msg.h"
#include "field_debug.h"

f32 func_00214870(f32 x);

/* Snaps a direction to whichever of the four axis directions in the ground
 * plane it is nearest; y is kept. */
void VecSnapToAxisD(f32 *in, f32 *out) {
    f32 x = *in++;
    f32 y = in[0];
    f32 z = in[1];
    f32 lengthSq = x * x + z * z;
    f32 scale = func_00214870(lengthSq);
    f32 angle;

    z *= scale;
    x *= scale;
    (*(f32 (**)(f32))0x101994)(lengthSq);
    angle = (*(f32 (**)(f32))0x101904)(-z);
    if (angle < 0.7853981f) {
        *out++ = 0;
        out[0] = y;
        out[1] = -1.0f;
    } else if (angle < 2.3561946f) {
        if (x < 0) {
            *out++ = -1.0f;
        } else {
            *out++ = 1.0f;
        }
        out[0] = y;
        out[1] = 0;
    } else {
        *out++ = 0;
        out[0] = y;
        out[1] = 1.0f;
    }
}

extern u8 gFieldMenuOpen;
extern u16 D_00236E0C; /* frames until the noted message is closed */
extern u16 D_00236E0E; /* that message's id */

s32 func_002220D8(void);
void func_00222518(f32 *a, f32 *b);
void MsgClose(void);
void MsgFrameUpdate(void);
void MsgFrameDraw(void);

typedef struct {
    u8 flags;
    s8 attr;
    s8 bank;
    s8 sample;
    u32 key;
} DebugSound;

typedef struct {
    u8 state;
    s8 type;
    s8 unk2;
    s8 unk3;
    s32 unk4;
    s32 position;
} DebugSoundState;

typedef struct {
    s32 handle;
    s32 sound;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} DebugSoundRequest;

typedef struct {
    s32 handle;
    s32 sound;
} DebugSoundLoad;

typedef struct {
    s8 play;
    s8 stop;
    s8 load;
} DebugSoundResult;

extern char *D_002366C8[];
extern char *D_002366F8[];
extern char *D_00236700[];
extern s32 D_0023670C;
extern s32 D_00236710[];
extern s32 D_00236720;
extern s32 D_00236724;
extern char D_00236728[];
extern DebugSoundResult D_00245980;
extern s32 D_00245984;
extern s32 D_00245988;
extern DebugSoundState D_00245990;
extern s32 D_002459A4;

s32 DebugLoadFile(char *name);
void func_0019C270(f32 value);
f32 func_0019C280(void);
void func_0019C290(f32 value);
f32 func_0019C2A0(void);

#define DebugSprintf (*(void (**)(char *, const char *, ...))0x101998)

static __inline__ s8 DebugSoundBank(void) {
    return D_00245990.unk2;
}

void DebugSoundPage(void) {
    DebugSoundRequest request;
    DebugSoundLoad load;
    DebugSound *sound;
    s64 showStep;
    s32 i;

    showStep = 0;
    sound = &(**(DebugSound ***)0x104000)[D_0023670C];
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->unkC & 0x10000) {
            if (gFieldPad->pressed & 0x10) {
                D_002459A4--;
            }
            if (gFieldPad->pressed & 0x20) {
                D_002459A4++;
            }
            if (D_002459A4 < 0) {
                D_002459A4 = 7;
            }
            if (D_002459A4 >= 8) {
                D_002459A4 = 0;
            }
        }
        switch (D_002459A4) {
        case 0: {
            f32 volume;
            u32 held;

            D_00236724 = 0;
            volume = func_0019C280();
            held = gFieldPad->held;
            if (held & 0x40) {
                volume -= 1.0f;
            }
            if (held & 0x80) {
                volume += 1.0f;
            }
            if (volume < 1.0f) {
                volume = 1.0f;
            }
            func_0019C270(volume);
            break;
        }
        case 1: {
            f32 pitch;
            u32 held;

            D_00236724 = 1;
            pitch = func_0019C2A0();
            held = gFieldPad->held;
            if (held & 0x40) {
                pitch *= 0.969697f;
            }
            if (held & 0x80) {
                pitch *= 1.03125f;
            }
            func_0019C290(pitch);
            break;
        }
        case 2:
            D_00236724 = 2;
            if (gFieldPad->pressed & 0x40) {
                if (--D_00236720 < 0) {
                    D_00236720 = 3;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                if (++D_00236720 >= 4) {
                    D_00236720 = 0;
                }
            }
            break;
        case 3:
            D_00236724 = 3;
            if (gFieldPad->pressed & 0x40) {
                D_00236710[D_00236720]--;
            }
            if (gFieldPad->pressed & 0x80) {
                D_00236710[D_00236720]++;
            }
            break;
        case 4:
            D_00236724 = 4;
            if (gFieldPad->held & 0x10000) {
                u32 pressed;

                showStep = 1;
                if (gFieldPad->pressed & 0x40) {
                    D_00245988 *= 10;
                }
                pressed = gFieldPad->pressed;
                if (pressed & 0x80) {
                    D_00245988 /= 10;
                }
                if (D_00245988 <= 0) {
                    D_00245988 = 1;
                }
                if (D_00245988 >= 0x3E9) {
                    D_00245988 = 0x3E8;
                }
                if (pressed & 0x10) {
                    D_0023670C += D_00245988;
                }
                if (pressed & 0x20) {
                    D_0023670C -= D_00245988;
                }
            } else {
                u32 pressed = gFieldPad->pressed;

                if (pressed & 0x40) {
                    D_0023670C--;
                }
                if (pressed & 0x80) {
                    D_0023670C++;
                }
            }
            D_0023670C &= 0x1FFF;
            break;
        case 5:
            D_00236724 = 6;
            if (gFieldPad->pressed & 0x40) {
                if (--D_00245984 < 0) {
                    D_00245984 = 2;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                if (++D_00245984 >= 3) {
                    D_00245984 = 0;
                }
            }
            if (gFieldPad->pressed & 2) {
                switch (D_00245984) {
                case 0:
                    if ((sound->flags & 0x3F) == 9) {
                        DebugLoadFile(STR_0023D360);
                    }
                    load.sound = D_0023670C;
                    load.handle = D_00236710[D_00236720];
                    D_00245980.load = 

((s32 (*)(DebugSoundLoad *))*(s32 *)0x102220)(&load)
;
                    break;
                case 1:
                    request.sound = D_0023670C;
                    request.handle = D_00236710[D_00236720];
                    request.unk8 = 0;
                    request.unkC = 0;
                    request.unk10 = 0;
                    D_00245980.play = 

((s32 (*)(DebugSoundRequest *))*(s32 *)0x102238)(&request)
;
                    break;
                case 2:
                    D_00245980.stop = 
(*(s32 (**)(s32))0x102240)
(D_00236710[D_00236720]);
                    break;
                }
            }
            break;
        case 6:
            D_00236724 = 7;
            break;
        }
    }
    DebugPuts(0x20003, STR_0023D370);
    DebugPuts((D_00236724 + 5) | 0x10000, STR_0023D388);
    DebugPrintf(0x20005, STR_0023D390, func_0019C280());
    DebugPrintf(0x20006, STR_0023D3A8, func_0019C2A0());
    DebugPrintf(0x1C0006, STR_0023D3C0, **(s32 **)0x104004);
    if (showStep) {
        s32 digits = 0;
        s32 value = D_00245988;

        for (i = 0; i < 4; i++) {
            value /= 10;
            if (value) {
                digits++;
            }
        }
        DebugPuts(((9 - digits) << 0x10) | 8, STR_0023D3D8);
    }
    DebugPrintf(0x20007, STR_0023D3E0, D_00236720);
    DebugPrintf(0x20008, STR_0023D3F0, D_00236710[D_00236720]);
    DebugSprintf(D_00236728, STR_0023D400, D_0023670C, D_0023670C, D_002366F8[sound->flags >> 7]);
    DebugPuts(0x20009, D_00236728);
    DebugSprintf(D_00236728, STR_0023D418, D_002366C8[sound->flags & 0x3F], sound->attr, sound->bank, sound->sample, sound->key);
    DebugPuts(0x4000A, D_00236728);
    DebugPrintf(0x2000B, D_00236700[D_00245984]);
    DebugPrintf(0x2000C, STR_0023D440);
    DebugPuts((D_00236720 * 3 + 0xE) | 0x10000, STR_0023D450);
    for (i = 0; i < 4; i++) {
        s32 ret = (*(s32 (**)(s32, DebugSoundState *))0x10222C)(D_00236710[i], &D_00245990);

        DebugSprintf(D_00236728, STR_0023D458, D_00236710[i], D_00236710[i], ret);
        DebugPuts((i * 3 + 0xF) | 0x20000, D_00236728);
        DebugSprintf(D_00236728, STR_0023D470, D_00245990.state, D_002366C8[D_00245990.type], DebugSoundBank(),
                     D_00245990.unk3);
        DebugPuts((i * 3 + 0x10) | 0x40000, D_00236728);
        DebugSprintf(D_00236728, STR_0023D490, D_00245990.unk4, D_00245990.position);
        DebugPuts((i * 3 + 0x11) | 0x40000, D_00236728);
    }
    if (D_00245980.play != 0) {
        DebugSprintf(D_00236728, STR_0023D4A8, D_00245980.play);
        DebugPuts(0x6000B, D_00236728);
    }
    if (D_00245980.stop != 0) {
        DebugSprintf(D_00236728, STR_0023D4B0, D_00245980.stop);
        DebugPuts(0x10000B, D_00236728);
    }
    if (D_00245980.load != 0) {
        DebugSprintf(D_00236728, STR_0023D4B8, D_00245980.load);
        DebugPuts(0x1A000B, D_00236728);
    }
}
