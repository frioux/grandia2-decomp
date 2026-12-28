#include "common.h"
#include "field_debug.h"

typedef struct {
    /* 0x00 */ s16 number;
    /* 0x02 */ s8 kind;
    /* 0x03 */ u8 flags;
    /* 0x04 */ f32 px;
    /* 0x08 */ f32 py;
    /* 0x0C */ f32 pz;
    /* 0x10 */ f32 dx;
    /* 0x14 */ f32 dy;
    /* 0x18 */ f32 dz;
    /* 0x1C */ f32 near;
    /* 0x20 */ f32 far;
    /* 0x24 */ f32 ambient;
    /* 0x28 */ f32 red;
    /* 0x2C */ f32 green;
    /* 0x30 */ f32 blue;
    /* 0x34 */ f32 inner;
    /* 0x38 */ f32 outer;
    /* 0x3C */ f32 diffuse;
    /* 0x40 */ f32 specular;
} DebugLight;

typedef struct {
    s32 value;
    char *name;
} DebugLightKind;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} LightVector;

extern DebugLightKind D_00236660[];
extern char *D_00236688[];
extern s32 D_00236690;
extern s32 D_00236694;
extern f32 D_00236698;
extern f32 D_0023669C;
extern f32 D_002366A0;
extern f32 D_002366A4;
extern f32 D_002366A8;
extern f32 D_002366AC;
extern s32 D_002366B0;
extern f32 D_002366B4;
extern s32 D_00239824;
extern s32 D_00245960;
extern s32 D_00245964;
extern DebugLight *D_0024596C;

f32 func_00214760(LightVector *a, LightVector *b);
f32 func_00214870(f32 value);
void func_00218330(f32 r, f32 g, f32 b);
void func_00218348(f32 *r, f32 *g, f32 *b);
void func_00218380(f32 r, f32 g, f32 b);
void func_00218398(f32 *r, f32 *g, f32 *b);
s32 func_0021A460(void);
void func_0021A470(s32 count);
DebugLight *func_0021A488(s32 index);
f32 fabsf(f32 x);

#define AbsInt (*(s32 (**)(s32))0x101900)
#define ASin (*(f32 (**)(f32))0x101908)
#define Sin (*(f32 (**)(s32))0x100A44)
#define Cos (*(f32 (**)(s32))0x100598)
#define Tan (*(f32 (**)(s32))0x100A60)
#define Sqrt (*(f32 (**)(f32))0x100A4C)
#define SetAmbient (*(void (**)(f32, f32, f32))0x103384)
#define SetFogMode (*(void (**)(s32))0x10335C)
#define SetFogColour (*(void (**)(f32, f32, f32))0x103388)
#define SetFogDensity (*(void (**)(f32))0x103360)
#define RADIANS_TO_ANGLE(a) ((s32)((a) * 65536.0 / 6.283184))
#define ANGLE(a) ((a) * 360.0 / 65536.0)

void DebugLightPage(void) {
    LightVector v[2]; /* only the second is used */
    char *name;
    s32 i;

    func_00218398(&D_00236698, &D_0023669C, &D_002366A0);
    func_00218348(&D_002366A4, &D_002366A8, &D_002366AC);
    if (D_00236694 >= func_0021A460()) {
        D_00236694 = func_0021A460();
    }
    D_0024596C = func_0021A488(D_00236694);
    {
        f32 y = -D_0024596C->dy;
        f32 x = D_0024596C->dx;
        f32 mx = -x;
        f32 z = -D_0024596C->dz;

        if (AbsInt(y) > 0.999999f) {
            D_00245960 = 0x4000;
            D_00245964 = 0;
        } else {
            f32 scale;

            v[1].x = mx;
            v[1].y = 0.0f;
            v[1].z = z;
            v[1].w = 0.0f;
            scale = func_00214870(func_00214760(&v[1], &v[1]));
            if (z < 0.0f) {
                D_00245964 = RADIANS_TO_ANGLE(ASin(x * scale));
            } else if (mx < 0.0f) {
                D_00245964 = 0x8000 - RADIANS_TO_ANGLE(ASin(x * scale));
            } else {
                D_00245964 = -0x8000 - RADIANS_TO_ANGLE(ASin(x * scale));
            }
            D_00245960 = RADIANS_TO_ANGLE(ASin(y));
        }
    }
    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            if (--D_00236690 < 0) {
                D_00236690 = 0x27;
            }
        }
        if (gFieldPad->pressed & 0x20) {
            if (++D_00236690 >= 0x28) {
                D_00236690 = 0;
            }
        }
        switch (D_00236690) {
        case 0:
            {
                s32 count = func_0021A460();

                if (gFieldPad->pressed & 0x40) {
                    if (count == 3) {
                        func_0021A470(3);
                    }
                    if (count >= 4) {
                        func_0021A470(--count);
                    }
                }
                if (gFieldPad->pressed & 0x80) {
                    func_0021A470(++count);
                }
                if (D_00236694 >= count) {
                    D_00236694 = count - 1;
                }
            }
            break;
        case 1:
            if (gFieldPad->pressed & 0x40) {
                if (--D_00236694 < 0) {
                    D_00236694 = 0;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                D_00236694++;
                if (D_00236694 >= func_0021A460()) {
                    D_00236694 = func_0021A460() - 1;
                }
            }
            {
                f32 y = -D_0024596C->dy;
                f32 x = D_0024596C->dx;
                f32 mx = -x;
                f32 z = -D_0024596C->dz;

                if (fabsf(y) > 0.999999f) {
                    D_00245960 = 0x4000;
                    D_00245964 = 0;
                } else {
                    f32 scale;

                    v[1].x = mx;
                    v[1].y = 0.0f;
                    v[1].z = z;
                    v[1].w = 0.0f;
                    scale = func_00214870(func_00214760(&v[1], &v[1]));
                    if (z < 0.0f) {
                        D_00245964 = RADIANS_TO_ANGLE(ASin(x * scale));
                    } else if (mx < 0.0f) {
                        D_00245964 = 0x8000 - RADIANS_TO_ANGLE(ASin(x * scale));
                    } else {
                        D_00245964 = -0x8000 - RADIANS_TO_ANGLE(ASin(x * scale));
                    }
                    D_00245960 = RADIANS_TO_ANGLE(ASin(y));
                }
            }
            break;
        case 2:
            for (i = 0; i < 8; i++) {
                if (D_00236660[i].value == D_0024596C->kind) {
                    name = D_00236660[i].name;
                    break;
                }
            }
            if (gFieldPad->pressed & 0x40) {
                if (i >= 0) {
                    i--;
                } else {
                    i = 0;
                }
                D_0024596C->kind = D_00236660[i].value;
            }
            if (gFieldPad->pressed & 0x80) {
                if (i >= 5) {
                    i = 0;
                } else {
                    i++;
                }
                D_0024596C->kind = D_00236660[i].value;
            }
            break;
        case 3:
            if (gFieldPad->pressed & 0xC0) {
                D_0024596C->flags ^= 1;
            }
            break;
        case 4:
            if (gFieldPad->pressed & 0xC0) {
                if (D_0024596C->specular != 0.0f) {
                    D_0024596C->specular = 0.0f;
                } else {
                    D_0024596C->specular = 0.5f;
                }
            }
            break;
        case 5:
            if (gFieldPad->held & 0x40) {
                D_00245960 -= 0xB6;
                if (D_00245960 < -0x4000) {
                    D_00245960 = -0x4000;
                }
            }
            if (gFieldPad->held & 0x80) {
                D_00245960 += 0xB6;
                if (D_00245960 > 0x4000) {
                    D_00245960 = 0x4000;
                }
            }
            break;
        case 6:
            if (gFieldPad->held & 0x40) {
                D_00245964 -= 0xB6;
            }
            if (gFieldPad->held & 0x80) {
                D_00245964 += 0xB6;
            }
            break;
        case 7:
            if (gFieldPad->held & 0x40) {
                D_0024596C->px -= 5.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_0024596C->px += 5.0f;
            }
            break;
        case 8:
            if (gFieldPad->held & 0x40) {
                D_0024596C->py -= 5.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_0024596C->py += 5.0f;
            }
            break;
        case 9:
            if (gFieldPad->held & 0x40) {
                D_0024596C->pz -= 5.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_0024596C->pz += 5.0f;
            }
            break;
        case 10:
            if (gFieldPad->held & 0x40) {
                D_0024596C->diffuse -= 0.02f;
            }
            if (gFieldPad->held & 0x80) {
                D_0024596C->diffuse += 0.02f;
            }
            break;
        case 11:
            if (gFieldPad->held & 0x40) {
                D_0024596C->specular -= 0.02f;
            }
            if (gFieldPad->held & 0x80) {
                D_0024596C->specular += 0.02f;
            }
            break;
        case 12:
            if (gFieldPad->held & 0x40) {
                D_0024596C->ambient -= 0.02f;
            }
            if (gFieldPad->held & 0x80) {
                D_0024596C->ambient += 0.02f;
            }
            break;
        case 13:
            if (gFieldPad->held & 0x40) {
                D_0024596C->red -= 0.02f;
            }
            if (gFieldPad->held & 0x80) {
                D_0024596C->red += 0.02f;
            }
            break;
        case 14:
            if (gFieldPad->held & 0x40) {
                D_0024596C->green -= 0.02f;
            }
            if (gFieldPad->held & 0x80) {
                D_0024596C->green += 0.02f;
            }
            break;
        case 15:
            if (gFieldPad->held & 0x40) {
                D_0024596C->blue -= 0.02f;
            }
            if (gFieldPad->held & 0x80) {
                D_0024596C->blue += 0.02f;
            }
            break;
        case 16:
            if (gFieldPad->held & 0x40) {
                D_0024596C->inner -= 182.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_0024596C->inner += 182.0f;
            }
            break;
        case 17:
            if (gFieldPad->held & 0x40) {
                D_0024596C->outer -= 182.0f;
            }
            if (gFieldPad->held & 0x80) {
                D_0024596C->outer += 182.0f;
            }
            break;
        case 18:
            if (gFieldPad->held & 0x40) {
                D_0024596C->near -= D_0024596C->near * 0.05f;
            }
            if (gFieldPad->held & 0x80) {
                D_0024596C->near += D_0024596C->near * 0.05f;
            }
            break;
        case 19:
            if (gFieldPad->held & 0x40) {
                D_0024596C->far -= D_0024596C->far * 0.05f;
            }
            if (gFieldPad->held & 0x80) {
                D_0024596C->far += D_0024596C->far * 0.05f;
            }
            break;
        case 26:
            if (gFieldPad->held & 0x40) {
                D_00239824--;
            }
            if (gFieldPad->held & 0x80) {
                D_00239824++;
            }
            break;
        case 30:
            if (gFieldPad->pressed & 0x40) {
                D_002366B4 -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                D_002366B4 += 0.1f;
            }
            break;
        case 33:
            if (gFieldPad->pressed & 0x40) {
                D_002366A4 -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                D_002366A4 += 0.1f;
            }
            break;
        case 34:
            if (gFieldPad->pressed & 0x40) {
                D_002366A8 -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                D_002366A8 += 0.1f;
            }
            break;
        case 35:
            if (gFieldPad->pressed & 0x40) {
                D_002366AC -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                D_002366AC += 0.1f;
            }
            break;
        case 36:
            if (gFieldPad->pressed & 0x40) {
                if (--D_002366B0 < 0) {
                    D_002366B0 = 4;
                }
            }
            if (gFieldPad->pressed & 0x80) {
                if (++D_002366B0 >= 5) {
                    D_002366B0 = 0;
                }
            }
            break;
        case 37:
            if (gFieldPad->pressed & 0x40) {
                D_00236698 -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                D_00236698 += 0.1f;
            }
            break;
        case 38:
            if (gFieldPad->pressed & 0x40) {
                D_0023669C -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                D_0023669C += 0.1f;
            }
            break;
        case 39:
            if (gFieldPad->pressed & 0x40) {
                D_002366A0 -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                D_002366A0 += 0.1f;
            }
            break;
        }
    }
    {
        f32 x;
        f32 y;
        f32 z;

        if (D_00245960 >= 0x4000) {
            x = 0.0f;
            y = -1.0f;
            z = 0.0f;
        } else {
            x = Sin(D_00245964) * Cos(D_00245960);
            z = Cos(D_00245964) * Cos(D_00245960);
            y = -Tan(D_00245960) * Sqrt(x * x + z * z);
        }
        D_0024596C->dx = x;
        D_0024596C->dy = y;
        D_0024596C->dz = z;
    }
    SetAmbient(D_00236698, D_0023669C, D_002366A0);
    SetFogMode(D_002366B0);
    SetFogColour(D_002366A4, D_002366A8, D_002366AC);
    SetFogDensity(D_002366B4);
    func_00218380(D_00236698, D_0023669C, D_002366A0);
    func_00218330(D_002366A4, D_002366A8, D_002366AC);
    if (D_00236690 < 0x15) {
        DebugPuts((D_00236690 + 4) | 0x10000, STR_0023CF60);
    } else {
        DebugPuts((D_00236690 - 0x10) | 0x160000, STR_0023CF60);
    }
    DebugPuts(0xA0002, STR_0023CF68);
    DebugPrintf(0x20004, STR_0023CF70, func_0021A460());
    DebugPrintf(0x20005, STR_0023CF80, D_00236694);
    DebugPrintf(0xF0005, STR_0023CF90, D_0024596C->number);
    for (i = 0; i < 8; i++) {
        if (D_00236660[i].value == D_0024596C->kind) {
            name = D_00236660[i].name;
            break;
        }
    }
    DebugPrintf(0x20006, STR_0023CFA0, name);
    DebugPrintf(0x20007, STR_0023CFB0, D_00236688[D_0024596C->flags & 1]);
    DebugPrintf(0x20008, STR_0023CFC0, D_00236688[D_0024596C->specular > 0.0f]);
    DebugPrintf(0x20009, STR_0023CFD0, ANGLE(D_00245960));
    DebugPrintf(0x2000A, STR_0023CFE0, ANGLE(D_00245964));
    DebugPrintf(0x2000B, STR_0023CFF0, D_0024596C->px);
    DebugPrintf(0x2000C, STR_0023D000, D_0024596C->py);
    DebugPrintf(0x2000D, STR_0023D010, D_0024596C->pz);
    DebugPrintf(0x2000E, STR_0023D020, D_0024596C->diffuse);
    DebugPrintf(0x2000F, STR_0023D038, D_0024596C->specular);
    DebugPrintf(0x20010, STR_0023D050, D_0024596C->ambient);
    DebugPrintf(0x20011, STR_0023D068, D_0024596C->red);
    DebugPrintf(0x20012, STR_0023D080, D_0024596C->green);
    DebugPrintf(0x20013, STR_0023D098, D_0024596C->blue);
    DebugPrintf(0x20014, STR_0023D0B0, D_0024596C->inner);
    DebugPrintf(0x20015, STR_0023D0C8, D_0024596C->outer);
    DebugPrintf(0x20016, STR_0023D0E0, D_0024596C->near);
    DebugPrintf(0x20017, STR_0023D0F8, D_0024596C->far);
    DebugPrintf(0x170009, STR_0023D110, D_00239824);
    DebugPrintf(0x17000E, STR_0023D120, D_002366B4);
    DebugPuts(0x170010, STR_0023D138);
    DebugPrintf(0x170011, STR_0023D148, D_002366A4);
    DebugPrintf(0x170012, STR_0023D160, D_002366A8);
    DebugPrintf(0x170013, STR_0023D178, D_002366AC);
    DebugPrintf(0x170014, STR_0023D190, D_002366B0);
    DebugPrintf(0x170015, STR_0023D1A0, D_00236698);
    DebugPrintf(0x170016, STR_0023D1B8, D_0023669C);
    DebugPrintf(0x170017, STR_0023D1D0, D_002366A0);
}
