/*
 * The debug page that edits the lights.
 */
#include "common.h"
#include "field_debug.h"
#include "slots.h"
#include "field_light.h"

#define RADIANS_TO_ANGLE(a) ((s32)((a) * 65536.0 / 6.283184))
#define ANGLE(a) ((a) * 360.0 / 65536.0)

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
extern f32 gDebugSpecOffsetR;
extern f32 gDebugSpecOffsetG;
extern f32 gDebugSpecOffsetB;
extern f32 gDebugSpecThresholdR;
extern f32 gDebugSpecThresholdG;
extern f32 gDebugSpecThresholdB;
extern s32 gDebugSpecExponent;
extern f32 gDebugLightCalcThreshold;
extern s32 gCamFollowId;
extern s32 gDebugLightPitch;
extern s32 gDebugLightYaw;
extern FieldLight *gDebugLight;

f32 VuVecDot(LightVector *a, LightVector *b);
f32 InvSqrt(f32 value);
void LightSetSpecThreshold(f32 r, f32 g, f32 b);
void LightGetSpecThreshold(f32 *r, f32 *g, f32 *b);
void LightSetSpecOffset(f32 r, f32 g, f32 b);
void LightGetSpecOffset(f32 *r, f32 *g, f32 *b);
s32 FldPointLightGetCount(void);
void FldPointLightSetCount(s32 count);
f32 fabsf(f32 x);

/* the LIGHT page: edits the point lights and the specular settings */
void DebugLightPage(void) {
    LightVector v[2]; /* only the second is used */
    char *name;
    s32 i;

    LightGetSpecOffset(&gDebugSpecOffsetR, &gDebugSpecOffsetG, &gDebugSpecOffsetB);
    LightGetSpecThreshold(&gDebugSpecThresholdR, &gDebugSpecThresholdG, &gDebugSpecThresholdB);
    if (gDebugLightIndex >= FldPointLightGetCount()) {
        gDebugLightIndex = FldPointLightGetCount();
    }
    gDebugLight = FldPointLightGet(gDebugLightIndex);
    {
        f32 y = -gDebugLight->direction[1];
        f32 x = gDebugLight->direction[0];
        f32 mx = -x;
        f32 z = -gDebugLight->direction[2];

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
                f32 y = -gDebugLight->direction[1];
                f32 x = gDebugLight->direction[0];
                f32 mx = -x;
                f32 z = -gDebugLight->direction[2];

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
                if (gDebugLight->intensity[1] != 0.0f) {
                    gDebugLight->intensity[1] = 0.0f;
                } else {
                    gDebugLight->intensity[1] = 0.5f;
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
                gDebugLight->pos[0] -= 5.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->pos[0] += 5.0f;
            }
            break;
        case 8:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->pos[1] -= 5.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->pos[1] += 5.0f;
            }
            break;
        case 9:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->pos[2] -= 5.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->pos[2] += 5.0f;
            }
            break;
        case 10:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->intensity[0] -= 0.02f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->intensity[0] += 0.02f;
            }
            break;
        case 11:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->intensity[1] -= 0.02f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->intensity[1] += 0.02f;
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
                gDebugLight->color[0] -= 0.02f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->color[0] += 0.02f;
            }
            break;
        case 14:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->color[1] -= 0.02f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->color[1] += 0.02f;
            }
            break;
        case 15:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->color[2] -= 0.02f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->color[2] += 0.02f;
            }
            break;
        case 16:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->spotAngle[0] -= 182.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->spotAngle[0] += 182.0f;
            }
            break;
        case 17:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->spotAngle[1] -= 182.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->spotAngle[1] += 182.0f;
            }
            break;
        case 18:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->range[0] -= gDebugLight->range[0] * 0.05f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->range[0] += gDebugLight->range[0] * 0.05f;
            }
            break;
        case 19:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLight->range[1] -= gDebugLight->range[1] * 0.05f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLight->range[1] += gDebugLight->range[1] * 0.05f;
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
                gDebugLightCalcThreshold -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugLightCalcThreshold += 0.1f;
            }
            break;
        case 33:
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugSpecThresholdR -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugSpecThresholdR += 0.1f;
            }
            break;
        case 34:
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugSpecThresholdG -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugSpecThresholdG += 0.1f;
            }
            break;
        case 35:
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugSpecThresholdB -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugSpecThresholdB += 0.1f;
            }
            break;
        case 36:
            if (gFieldPad->pressed & PAD_LEFT) {
                if (--gDebugSpecExponent < 0) {
                    gDebugSpecExponent = 4;
                }
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                if (++gDebugSpecExponent >= 5) {
                    gDebugSpecExponent = 0;
                }
            }
            break;
        case 37:
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugSpecOffsetR -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugSpecOffsetR += 0.1f;
            }
            break;
        case 38:
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugSpecOffsetG -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugSpecOffsetG += 0.1f;
            }
            break;
        case 39:
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugSpecOffsetB -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugSpecOffsetB += 0.1f;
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
        gDebugLight->direction[0] = x;
        gDebugLight->direction[1] = y;
        gDebugLight->direction[2] = z;
    }
    SpecSetOffset(gDebugSpecOffsetR, gDebugSpecOffsetG, gDebugSpecOffsetB);
    SpecSetExponent(gDebugSpecExponent);
    SpecSetThreshold(gDebugSpecThresholdR, gDebugSpecThresholdG, gDebugSpecThresholdB);
    LightSetCalcThreshold(gDebugLightCalcThreshold);
    LightSetSpecOffset(gDebugSpecOffsetR, gDebugSpecOffsetG, gDebugSpecOffsetB);
    LightSetSpecThreshold(gDebugSpecThresholdR, gDebugSpecThresholdG, gDebugSpecThresholdB);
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
    DebugPrintf(0x20008, STR_0023CFC0, gDebugLightSwitchNames[gDebugLight->intensity[1] > 0.0f]);
    DebugPrintf(0x20009, STR_0023CFD0, ANGLE(gDebugLightPitch));
    DebugPrintf(0x2000A, STR_0023CFE0, ANGLE(gDebugLightYaw));
    DebugPrintf(0x2000B, STR_0023CFF0, gDebugLight->pos[0]);
    DebugPrintf(0x2000C, STR_0023D000, gDebugLight->pos[1]);
    DebugPrintf(0x2000D, STR_0023D010, gDebugLight->pos[2]);
    DebugPrintf(0x2000E, STR_0023D020, gDebugLight->intensity[0]);
    DebugPrintf(0x2000F, STR_0023D038, gDebugLight->intensity[1]);
    DebugPrintf(0x20010, STR_0023D050, gDebugLight->ambient);
    DebugPrintf(0x20011, STR_0023D068, gDebugLight->color[0]);
    DebugPrintf(0x20012, STR_0023D080, gDebugLight->color[1]);
    DebugPrintf(0x20013, STR_0023D098, gDebugLight->color[2]);
    DebugPrintf(0x20014, STR_0023D0B0, gDebugLight->spotAngle[0]);
    DebugPrintf(0x20015, STR_0023D0C8, gDebugLight->spotAngle[1]);
    DebugPrintf(0x20016, STR_0023D0E0, gDebugLight->range[0]);
    DebugPrintf(0x20017, STR_0023D0F8, gDebugLight->range[1]);
    DebugPrintf(0x170009, STR_0023D110, gCamFollowId);
    DebugPrintf(0x17000E, STR_0023D120, gDebugLightCalcThreshold);
    DebugPuts(0x170010, STR_0023D138);
    DebugPrintf(0x170011, STR_0023D148, gDebugSpecThresholdR);
    DebugPrintf(0x170012, STR_0023D160, gDebugSpecThresholdG);
    DebugPrintf(0x170013, STR_0023D178, gDebugSpecThresholdB);
    DebugPrintf(0x170014, STR_0023D190, gDebugSpecExponent);
    DebugPrintf(0x170015, STR_0023D1A0, gDebugSpecOffsetR);
    DebugPrintf(0x170016, STR_0023D1B8, gDebugSpecOffsetG);
    DebugPrintf(0x170017, STR_0023D1D0, gDebugSpecOffsetB);
}
