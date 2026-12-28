/* PARKED at score 520: the clear colour is split into other registers, and
 * two string addresses are formed at other points. */
#include "common.h"
#include "field_debug.h"

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s8 unk3;
    u8 unk4;
    u8 unk5;
} DebugEffect;

extern char *D_00236490[];
extern char *D_00236498[];
extern s32 D_00236628;
extern s32 D_0023662C;
extern s32 D_0023981C;
extern char D_0023C168[];

DebugEffect *func_00229B48(void);
void func_002220B0(void);
void func_002220C8(void);
s32 func_002220D8(void);
void func_00222148(s32 color);
void func_00222178(u8 *color);
void func_002221E0(f32 a, f32 b, f32 c, f32 d);
void func_00222400(f32 *a, f32 *b, f32 *c, f32 *d);
void func_00222500(s32 color, f32 rate);
void func_00222518(u8 *color, f32 *rate);
f32 fabsf(f32 x);

void DebugEffectPage(void) {
    s32 color;
    f32 rate;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    s32 color2;
    DebugEffect *effect;
    s32 r;
    s32 g;
    s32 b;
    s32 clearB;
    s32 clearG;
    s32 clearR;
    s32 r2;
    s32 g2;
    s32 b2;
    s32 on;

    DebugPrintf(0xA0002, STR_0023CA98);
    effect = func_00229B48();
    func_00222518((u8 *)&color, &rate);
    func_00222400(&unk8, &unkC, &unk10, &unk14);
    func_00222178((u8 *)&color2);
    r2 = (color2 >> 16) & 0xFF;
    clearB = D_0023981C & 0xFF;
    g2 = (color2 >> 8) & 0xFF;
    clearR = (D_0023981C >> 16) & 0xFF;
    clearG = (D_0023981C >> 8) & 0xFF;
    b2 = color2 & 0xFF;
    r = (color >> 16) & 0xFF;
    g = (color >> 8) & 0xFF;
    b = color & 0xFF;
    on = func_002220D8();
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            D_00236628--;
        }
        if (gFieldPad->pressed & 0x20) {
            D_00236628++;
        }
        if (D_00236628 >= 0x13) {
            D_00236628 = 0;
        }
        if (D_00236628 < 0) {
            D_00236628 = 0x12;
        }
        switch (D_00236628) {
        case 0: {
            u32 held = gFieldPad->held;

            D_0023662C = 1;
            if (held & 0x40) {
                r--;
            }
            if (held & 0x80) {
                r++;
            }
            if (r < 0) {
                r = 0;
            }
            if (r > 0xFF) {
                r = 0xFF;
            }
            break;
        }
        case 1: {
            u32 held = gFieldPad->held;

            D_0023662C = 2;
            if (held & 0x40) {
                g--;
            }
            if (held & 0x80) {
                g++;
            }
            if (g < 0) {
                g = 0;
            }
            if (g > 0xFF) {
                g = 0xFF;
            }
            break;
        }
        case 2: {
            u32 held = gFieldPad->held;

            D_0023662C = 3;
            if (held & 0x40) {
                b--;
            }
            if (held & 0x80) {
                b++;
            }
            if (b < 0) {
                b = 0;
            }
            if (b > 0xFF) {
                b = 0xFF;
            }
            break;
        }
        case 3: {
            u32 held = gFieldPad->held;

            D_0023662C = 4;
            if (held & 0x40) {
                rate -= 0.01f;
            }
            if (held & 0x80) {
                rate += 0.01f;
            }
            if (rate < 0.0f) {
                rate = 0.0f;
            }
            if (rate > 1.0f) {
                rate = 1.0f;
            }
            break;
        }
        case 4: {
            u32 held = gFieldPad->held;

            D_0023662C = 6;
            if (held & 0x40) {
                clearR--;
            }
            if (held & 0x80) {
                clearR++;
            }
            if (clearR < 0) {
                clearR = 0;
            }
            if (clearR > 0xFF) {
                clearR = 0xFF;
            }
            break;
        }
        case 5: {
            u32 held = gFieldPad->held;

            D_0023662C = 7;
            if (held & 0x40) {
                clearG--;
            }
            if (held & 0x80) {
                clearG++;
            }
            if (clearG < 0) {
                clearG = 0;
            }
            if (clearG > 0xFF) {
                clearG = 0xFF;
            }
            break;
        }
        case 6: {
            u32 held = gFieldPad->held;

            D_0023662C = 8;
            if (held & 0x40) {
                clearB--;
            }
            if (held & 0x80) {
                clearB++;
            }
            if (clearB < 0) {
                clearB = 0;
            }
            if (clearB > 0xFF) {
                clearB = 0xFF;
            }
            break;
        }
        case 7:
            D_0023662C = 9;
            if (gFieldPad->pressed & 0xC0) {
                if (func_002220D8()) {
                    func_002220C8();
                    on = 0;
                } else {
                    func_002220B0();
                    on = 1;
                }
            }
            break;
        case 8: {
            u32 held = gFieldPad->held;

            D_0023662C = 10;
            if (held & 0x40) {
                unk8 -= fabsf(unk8 * 0.02f);
            }
            if (held & 0x80) {
                unk8 += fabsf(unk8 * 0.02f);
            }
            break;
        }
        case 9: {
            u32 held = gFieldPad->held;

            D_0023662C = 11;
            if (held & 0x40) {
                unkC -= 0.01;
            }
            if (held & 0x80) {
                unkC += 0.01;
            }
            if (unkC < 0.0f) {
                unkC = 0.0f;
            }
            break;
        }
        case 10: {
            u32 held = gFieldPad->held;

            D_0023662C = 12;
            if (held & 0x40) {
                unk10 -= fabsf(unk10 * 0.02f);
            }
            if (held & 0x80) {
                unk10 += fabsf(unk10 * 0.02f);
            }
            break;
        }
        case 11: {
            u32 held = gFieldPad->held;

            D_0023662C = 13;
            if (held & 0x40) {
                unk14 -= 0.01;
            }
            if (held & 0x80) {
                unk14 += 0.01;
            }
            if (unk14 < 0.0f) {
                unk14 = 0.0f;
            }
            break;
        }
        case 12: {
            u32 held = gFieldPad->held;

            D_0023662C = 14;
            if (held & 0x40) {
                r2--;
            }
            if (held & 0x80) {
                r2++;
            }
            if (r2 < 0) {
                r2 = 0;
            }
            if (r2 > 0xFF) {
                r2 = 0xFF;
            }
            break;
        }
        case 13: {
            u32 held = gFieldPad->held;

            D_0023662C = 15;
            if (held & 0x40) {
                g2--;
            }
            if (held & 0x80) {
                g2++;
            }
            if (g2 < 0) {
                g2 = 0;
            }
            if (g2 > 0xFF) {
                g2 = 0xFF;
            }
            break;
        }
        case 14: {
            u32 held = gFieldPad->held;

            D_0023662C = 16;
            if (held & 0x40) {
                b2--;
            }
            if (held & 0x80) {
                b2++;
            }
            if (b2 < 0) {
                b2 = 0;
            }
            if (b2 > 0xFF) {
                b2 = 0xFF;
            }
            break;
        }
        case 15:
            D_0023662C = 17;
            if (gFieldPad->pressed & 0xC0) {
                effect->unk5 = 0;
                effect->unk4 = 0;
                effect->unk0 = ~effect->unk0 & 1;
            }
            break;
        case 16:
            D_0023662C = 18;
            if (gFieldPad->pressed & 0x40) {
                effect->unk1--;
            }
            if (gFieldPad->pressed & 0x80) {
                effect->unk1++;
            }
            if (effect->unk1 < 0) {
                effect->unk1 = 0;
            }
            break;
        case 17:
            D_0023662C = 19;
            if (gFieldPad->pressed & 0x40) {
                effect->unk2--;
            }
            if (gFieldPad->pressed & 0x80) {
                effect->unk2++;
            }
            if (effect->unk2 < 0) {
                effect->unk2 = 0;
            }
            break;
        case 18:
            D_0023662C = 20;
            if (gFieldPad->pressed & 0xC0) {
                effect->unk5 = 0;
                effect->unk4 = 0;
                effect->unk3 = ~effect->unk3 & 1;
            }
            break;
        }
    }
    D_0023981C = (clearR << 16) | (clearG << 8) | clearB;
    (*(void (**)(s32, s32, s32))0x100954)(D_0023981C, D_0023981C, D_0023981C);
    color = (r << 16) | (g << 8) | b;
    color2 = (r2 << 16) | (g2 << 8) | b2;
    func_00222500(color, rate);
    func_002221E0(unk8, unkC, unk10, unk14);
    func_00222148(color2);
    DebugPuts((D_0023662C + 5) | 0x10000, D_0023C168);
    DebugPuts(0x20005, STR_0023CAA0);
    DebugPrintf(0x20006, STR_0023CAB0, r / 255.0f);
    DebugPrintf(0x20007, STR_0023CAC8, g / 255.0f);
    DebugPrintf(0x20008, STR_0023CAE0, b / 255.0f);
    DebugPrintf(0x20009, STR_0023CAF8, rate);
    DebugPuts(0x2000A, STR_0023CB10);
    DebugPrintf(0x2000B, STR_0023CB20, clearR);
    DebugPrintf(0x2000C, STR_0023CB30, clearG);
    DebugPrintf(0x2000D, STR_0023CB40, clearB);
    DebugPrintf(0x2000E, STR_0023CB50, D_00236490[on]);
    DebugPrintf(0x2000F, STR_0023CB60, unk8);
    DebugPrintf(0x20010, STR_0023CB78, unkC);
    DebugPrintf(0x20011, STR_0023CB90, unk10);
    DebugPrintf(0x20012, STR_0023CB78, unk14);
    DebugPrintf(0x20013, STR_0023CAB0, r2 / 255.0f);
    DebugPrintf(0x20014, STR_0023CAC8, g2 / 255.0f);
    DebugPrintf(0x20015, STR_0023CAE0, b2 / 255.0f);
    DebugPrintf(0x20016, STR_0023CBA8, D_00236490[effect->unk0]);
    DebugPrintf(0x20017, STR_0023CBB8, effect->unk1);
    DebugPrintf(0x20018, STR_0023CBC8, effect->unk2);
    DebugPrintf(0x20019, STR_0023CBD8, D_00236498[effect->unk3]);
}
