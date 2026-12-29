#include "common.h"
#include "field_debug.h"
#include "slots.h"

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

extern DebugLightKind gDebugLightKinds[];
extern char *gDebugLightSwitchNames[];
extern s32 gDebugLightPageCursor;
extern s32 gDebugLightIndex;
extern f32 D_00236698;
extern f32 D_0023669C;
extern f32 D_002366A0;
extern f32 D_002366A4;
extern f32 D_002366A8;
extern f32 D_002366AC;
extern s32 D_002366B0;
extern f32 D_002366B4;
extern s32 gCamFollowId;
extern s32 gDebugLightPitch;
extern s32 gDebugLightYaw;
extern DebugLight *gDebugLight;

f32 VuVecDot(LightVector *a, LightVector *b);
f32 InvSqrt(f32 value);
void func_00218330(f32 r, f32 g, f32 b);
void func_00218348(f32 *r, f32 *g, f32 *b);
void func_00218380(f32 r, f32 g, f32 b);
void func_00218398(f32 *r, f32 *g, f32 *b);
s32 FldPointLightGetCount(void);
void FldPointLightSetCount(s32 count);
DebugLight *FldPointLightGet(s32 index);
f32 fabsf(f32 x);

#define RADIANS_TO_ANGLE(a) ((s32)((a) * 65536.0 / 6.283184))
#define ANGLE(a) ((a) * 360.0 / 65536.0)

void DebugLightPage(void) {
    LightVector v[2]; /* only the second is used */
    char *name;
    s32 i;

    func_00218398(&D_00236698, &D_0023669C, &D_002366A0);
    func_00218348(&D_002366A4, &D_002366A8, &D_002366AC);
    if (gDebugLightIndex >= FldPointLightGetCount()) {
        gDebugLightIndex = FldPointLightGetCount();
    }
    gDebugLight = FldPointLightGet(gDebugLightIndex);
    {
        f32 y = -gDebugLight->dy;
        f32 x = gDebugLight->dx;
        f32 mx = -x;
        f32 z = -gDebugLight->dz;

        if (abs(y) > 0.999999f) {
            gDebugLightPitch = 0x4000;
            gDebugLightYaw = 0;
        } else {
            f32 scale;

            v[1].x = mx;
            v[1].y = 0.0f;
            v[1].z = z;
            v[1].w = 0.0f;
            scale = InvSqrt(VuVecDot(&v[1], &v[1]));
            if (z < 0.0f) {
                gDebugLightYaw = RADIANS_TO_ANGLE(asinf(x * scale));
            } else if (mx < 0.0f) {
                gDebugLightYaw = 0x8000 - RADIANS_TO_ANGLE(asinf(x * scale));
            } else {
                gDebugLightYaw = -0x8000 - RADIANS_TO_ANGLE(asinf(x * scale));
            }
            gDebugLightPitch = RADIANS_TO_ANGLE(asinf(y));
        }
    }
    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            if (--gDebugLightPageCursor < 0) {
                gDebugLightPageCursor = 0x27;
            }
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            if (++gDebugLightPageCursor >= 0x28) {
                gDebugLightPageCursor = 0;
            }
        }
        switch (gDebugLightPageCursor) {
        case 0:
            {
                s32 count = FldPointLightGetCount();

                if (gFieldPad->pressed & PAD_LEFT) {
                    if (count == 3) {
                        FldPointLightSetCount(3);
                    }
                    if (count >= 4) {
                        FldPointLightSetCount(--count);
                    }
                }
                if (gFieldPad->pressed & PAD_RIGHT) {
                    FldPointLightSetCount(++count);
                }
                if (gDebugLightIndex >= count) {
                    gDebugLightIndex = count - 1;
                }
            }
            break;
        case 1:
            if (gFieldPad->pressed & PAD_LEFT) {
                if (--gDebugLightIndex < 0) {
                    gDebugLightIndex = 0;
                }
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugLightIndex++;
                if (gDebugLightIndex >= FldPointLightGetCount()) {
                    gDebugLightIndex = FldPointLightGetCount() - 1;
                }
            }
            {
                f32 y = -gDebugLight->dy;
                f32 x = gDebugLight->dx;
                f32 mx = -x;
                f32 z = -gDebugLight->dz;

                if (fabsf(y) > 0.999999f) {
                    gDebugLightPitch = 0x4000;
                    gDebugLightYaw = 0;
                } else {
                    f32 scale;

                    v[1].x = mx;
                    v[1].y = 0.0f;
                    v[1].z = z;
                    v[1].w = 0.0f;
                    scale = InvSqrt(VuVecDot(&v[1], &v[1]));
                    if (z < 0.0f) {
                        gDebugLightYaw = RADIANS_TO_ANGLE(asinf(x * scale));
                    } else if (mx < 0.0f) {
                        gDebugLightYaw = 0x8000 - RADIANS_TO_ANGLE(asinf(x * scale));
                    } else {
                        gDebugLightYaw = -0x8000 - RADIANS_TO_ANGLE(asinf(x * scale));
                    }
                    gDebugLightPitch = RADIANS_TO_ANGLE(asinf(y));
                }
            }
            break;
        case 2:
            for (i = 0; i < 8; i++) {
                if (gDebugLightKinds[i].value == gDebugLight->kind) {
                    name = gDebugLightKinds[i].name;
                    break;
                }
            }
            if (gFieldPad->pressed & PAD_LEFT) {
                if (i >= 0) {
                    i--;
                } else {
                    i = 0;
                }
                gDebugLight->kind = gDebugLightKinds[i].value;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                if (i >= 5) {
                    i = 0;
                } else {
                    i++;
                }
                gDebugLight->kind = gDebugLightKinds[i].value;
            }
            break;
        case 3:
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                gDebugLight->flags ^= 1;
            }
            break;
        case 4:
            if (gFieldPad->pressed & (PAD_LEFT | PAD_RIGHT)) {
                if (gDebugLight->specular != 0.0f) {
                    gDebugLight->specular = 0.0f;
                } else {
                    gDebugLight->specular = 0.5f;
                }
            }
            break;
        case 5:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLightPitch -= 0xB6;
                if (gDebugLightPitch < -0x4000) {
                    gDebugLightPitch = -0x4000;
                }
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLightPitch += 0xB6;
                if (gDebugLightPitch > 0x4000) {
                    gDebugLightPitch = 0x4000;
                }
            }
            break;
        case 6:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLightYaw -= 0xB6;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLightYaw += 0xB6;
            }
            break;
        case 7:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->px -= 5.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->px += 5.0f;
            }
            break;
        case 8:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->py -= 5.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->py += 5.0f;
            }
            break;
        case 9:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->pz -= 5.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->pz += 5.0f;
            }
            break;
        case 10:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->diffuse -= 0.02f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->diffuse += 0.02f;
            }
            break;
        case 11:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->specular -= 0.02f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->specular += 0.02f;
            }
            break;
        case 12:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->ambient -= 0.02f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->ambient += 0.02f;
            }
            break;
        case 13:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->red -= 0.02f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->red += 0.02f;
            }
            break;
        case 14:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->green -= 0.02f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->green += 0.02f;
            }
            break;
        case 15:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->blue -= 0.02f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->blue += 0.02f;
            }
            break;
        case 16:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->inner -= 182.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->inner += 182.0f;
            }
            break;
        case 17:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->outer -= 182.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->outer += 182.0f;
            }
            break;
        case 18:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->near -= gDebugLight->near * 0.05f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->near += gDebugLight->near * 0.05f;
            }
            break;
        case 19:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->far -= gDebugLight->far * 0.05f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->far += gDebugLight->far * 0.05f;
            }
            break;
        case 26:
            if (gFieldPad->held & PAD_LEFT) {
                gCamFollowId--;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gCamFollowId++;
            }
            break;
        case 30:
            if (gFieldPad->pressed & PAD_LEFT) {
                D_002366B4 -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                D_002366B4 += 0.1f;
            }
            break;
        case 33:
            if (gFieldPad->pressed & PAD_LEFT) {
                D_002366A4 -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                D_002366A4 += 0.1f;
            }
            break;
        case 34:
            if (gFieldPad->pressed & PAD_LEFT) {
                D_002366A8 -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                D_002366A8 += 0.1f;
            }
            break;
        case 35:
            if (gFieldPad->pressed & PAD_LEFT) {
                D_002366AC -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                D_002366AC += 0.1f;
            }
            break;
        case 36:
            if (gFieldPad->pressed & PAD_LEFT) {
                if (--D_002366B0 < 0) {
                    D_002366B0 = 4;
                }
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                if (++D_002366B0 >= 5) {
                    D_002366B0 = 0;
                }
            }
            break;
        case 37:
            if (gFieldPad->pressed & PAD_LEFT) {
                D_00236698 -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                D_00236698 += 0.1f;
            }
            break;
        case 38:
            if (gFieldPad->pressed & PAD_LEFT) {
                D_0023669C -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                D_0023669C += 0.1f;
            }
            break;
        case 39:
            if (gFieldPad->pressed & PAD_LEFT) {
                D_002366A0 -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                D_002366A0 += 0.1f;
            }
            break;
        }
    }
    {
        f32 x;
        f32 y;
        f32 z;

        if (gDebugLightPitch >= 0x4000) {
            x = 0.0f;
            y = -1.0f;
            z = 0.0f;
        } else {
            x = njSin(gDebugLightYaw) * njCos(gDebugLightPitch);
            z = njCos(gDebugLightYaw) * njCos(gDebugLightPitch);
            y = -njTan(gDebugLightPitch) * njSqrt(x * x + z * z);
        }
        gDebugLight->dx = x;
        gDebugLight->dy = y;
        gDebugLight->dz = z;
    }
    func_0025E018(D_00236698, D_0023669C, D_002366A0);
    func_0025DD60(D_002366B0);
    func_0025E030(D_002366A4, D_002366A8, D_002366AC);
    func_0025DD80(D_002366B4);
    func_00218380(D_00236698, D_0023669C, D_002366A0);
    func_00218330(D_002366A4, D_002366A8, D_002366AC);
    if (gDebugLightPageCursor < 0x15) {
        DebugPuts((gDebugLightPageCursor + 4) | 0x10000, STR_0023CF60);
    } else {
        DebugPuts((gDebugLightPageCursor - 0x10) | 0x160000, STR_0023CF60);
    }
    DebugPuts(0xA0002, STR_0023CF68);
    DebugPrintf(0x20004, STR_0023CF70, FldPointLightGetCount());
    DebugPrintf(0x20005, STR_0023CF80, gDebugLightIndex);
    DebugPrintf(0xF0005, STR_0023CF90, gDebugLight->number);
    for (i = 0; i < 8; i++) {
        if (gDebugLightKinds[i].value == gDebugLight->kind) {
            name = gDebugLightKinds[i].name;
            break;
        }
    }
    DebugPrintf(0x20006, STR_0023CFA0, name);
    DebugPrintf(0x20007, STR_0023CFB0, gDebugLightSwitchNames[gDebugLight->flags & 1]);
    DebugPrintf(0x20008, STR_0023CFC0, gDebugLightSwitchNames[gDebugLight->specular > 0.0f]);
    DebugPrintf(0x20009, STR_0023CFD0, ANGLE(gDebugLightPitch));
    DebugPrintf(0x2000A, STR_0023CFE0, ANGLE(gDebugLightYaw));
    DebugPrintf(0x2000B, STR_0023CFF0, gDebugLight->px);
    DebugPrintf(0x2000C, STR_0023D000, gDebugLight->py);
    DebugPrintf(0x2000D, STR_0023D010, gDebugLight->pz);
    DebugPrintf(0x2000E, STR_0023D020, gDebugLight->diffuse);
    DebugPrintf(0x2000F, STR_0023D038, gDebugLight->specular);
    DebugPrintf(0x20010, STR_0023D050, gDebugLight->ambient);
    DebugPrintf(0x20011, STR_0023D068, gDebugLight->red);
    DebugPrintf(0x20012, STR_0023D080, gDebugLight->green);
    DebugPrintf(0x20013, STR_0023D098, gDebugLight->blue);
    DebugPrintf(0x20014, STR_0023D0B0, gDebugLight->inner);
    DebugPrintf(0x20015, STR_0023D0C8, gDebugLight->outer);
    DebugPrintf(0x20016, STR_0023D0E0, gDebugLight->near);
    DebugPrintf(0x20017, STR_0023D0F8, gDebugLight->far);
    DebugPrintf(0x170009, STR_0023D110, gCamFollowId);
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
