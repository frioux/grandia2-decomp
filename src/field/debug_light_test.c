/*
 * The debug light test page, a light circling the leader, after this file's
 * copies of the light accessors.
 */
#include "common.h"
#include "field_light.h"
#include "ninja.h"
#include "field_debug.h"
#include "field_party.h"
#include "slots.h"

extern s32 gDebugLightTextureLoaded;
extern s32 gDebugLightCursor;
extern char gDebugLightTexList[];
extern NJS_VECTOR gDebugLightSprite[];
extern char gDebugLightTexNames[];
extern f32 gDebugLightOffsetX;
extern f32 gDebugLightOffsetY;
extern f32 gDebugLightOffsetZ;
extern f32 gDebugLightRadiusX;
extern f32 gDebugLightRadiusZ;
extern f32 gDebugLightRadiusY;
extern f32 gDebugLightScaleAmount;
extern f32 gDebugLightColorAmount;
extern f32 gDebugLightOrbitSpeed;
extern f32 gDebugLightBobSpeed;
extern f32 gDebugLightScaleSpeed;
extern f32 gDebugLightColorSpeed;
extern f32 gDebugLightPhase;

void LightSetColor(FieldLight *light, f32 r, f32 g, f32 b);

void LightSetColor(FieldLight *light, f32 r, f32 g, f32 b) {
    light->color[0] = r;
    light->color[1] = g;
    light->color[2] = b;
}

void LightStub(void) {
}

void LightSetDirection(FieldLight *light, f32 *v) {
    light->direction[0] = *v++;
    light->direction[1] = *v;
    light->direction[2] = v[1];
}

void LightGetDirection(FieldLight *light, f32 *out) {
    *out++ = light->direction[0];
    *out = light->direction[1];
    out[1] = light->direction[2];
}

void LightSetDirectionXYZ(FieldLight *light, f32 x, f32 y, f32 z) {
    light->direction[0] = x;
    light->direction[1] = y;
    light->direction[2] = z;
}

void LightGetDirectionXYZ(FieldLight *light, f32 *out) {
    *out = light->direction[0];
    *out = light->direction[1]; /* the same place three times, as on the disc */
    *out = light->direction[2];
}

void LightSetIntensity(FieldLight *light, f32 a, f32 b) {
    light->intensity[0] = a;
    light->intensity[1] = b;
}

void LightGetIntensity(FieldLight *light, f32 *a, f32 *b) {
    *a = light->intensity[0];
    *b = light->intensity[1];
}

void LightSetSpotAngles(FieldLight *light, f32 a, f32 b) {
    light->spotAngle[0] = a;
    light->spotAngle[1] = b;
}

void LightSetRange(FieldLight *light, f32 a, f32 b) {
    light->range[0] = a;
    light->range[1] = b;
}

void LightSetPosition(FieldLight *light, f32 *pos) {
    light->pos[0] = *pos++;
    light->pos[1] = *pos;
    light->pos[2] = pos[1];
}

void LightGetPosition(FieldLight *light, f32 *out) {
    *out++ = light->pos[0];
    *out = light->pos[1];
    out[1] = light->pos[2];
}

void LightSetPositionXYZ(FieldLight *light, f32 x, f32 y, f32 z) {
    light->pos[0] = x;
    light->pos[1] = y;
    light->pos[2] = z;
}

void LightGetPositionXYZ(FieldLight *light, f32 *x, f32 *y, f32 *z) {
    *x = light->pos[0];
    *y = light->pos[1];
    *z = light->pos[2];
}

void LightOn(FieldLight *light) {
    light->flags |= 1;
}

void LightOff(FieldLight *light) {
    light->flags &= ~1;
}

/* circle a test light about the leader, its values tuned with the pad */
void DebugLightTestPage(void) {
    NJS_VECTOR pos;
    FieldActorModel *model;
    FieldLight *light;
    f32 r;
    f32 g;
    f32 z;

    if (gFieldPad->held & PAD_Y) {
        if (gFieldPad->pressed & PAD_UP) {
            gDebugLightCursor--;
        }
        if (gFieldPad->pressed & PAD_DOWN) {
            gDebugLightCursor++;
        }
        if (gDebugLightCursor >= 16) {
            gDebugLightCursor = 0;
        }
        if (gDebugLightCursor < 0) {
            gDebugLightCursor = 15;
        }
    }
    if (gDebugLightTextureLoaded == 0) {
        (*(void (**)(char *))gdFsChangeDirSlot)(STR_0023BD60);
        (*(void (**)(char *, char *, s32, s32))njSetTextureNameSlot)(gDebugLightTexNames, STR_0023BD68, 0, 0);
        (*(void (**)(char *))njLoadTextureSlot)(gDebugLightTexList);
        gDebugLightTextureLoaded = 1;
        gDebugLightOffsetX = 0.0f;
        gDebugLightOffsetY = 200.0f;
        gDebugLightOffsetZ = 0.0f;
        gDebugLightRadiusX = 20.0f;
        gDebugLightRadiusZ = 20.0f;
        gDebugLightRadiusY = 30.0f;
        gDebugLightScaleAmount = 1.0f;
        gDebugLightColorAmount = 0.1f;
        gDebugLightOrbitSpeed = 3.0f;
        gDebugLightBobSpeed = 2.0f;
        gDebugLightScaleSpeed = 0.0f;
        gDebugLightColorSpeed = 0.0f;
    }
    if (gFieldPad->held & PAD_Y) {
        switch (gDebugLightCursor) {
        case 0:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLightOffsetX -= 10.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLightOffsetX += 10.0f;
            }
            break;
        case 1:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLightOffsetY -= 10.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLightOffsetY += 10.0f;
            }
            break;
        case 2:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLightOffsetZ -= 10.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLightOffsetZ += 10.0f;
            }
            break;
        case 3:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLightRadiusX -= 10.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLightRadiusX += 10.0f;
            }
            break;
        case 4:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLightRadiusZ -= 10.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLightRadiusZ += 10.0f;
            }
            break;
        case 5:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLightRadiusY -= 1.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLightRadiusY += 1.0f;
            }
            break;
        case 6:
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugLightOrbitSpeed -= 1.0f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugLightOrbitSpeed += 1.0f;
            }
            break;
        case 7:
            if (gFieldPad->held & PAD_LEFT) {
                gDebugLightBobSpeed -= 1.0f;
            }
            if (gFieldPad->held & PAD_RIGHT) {
                gDebugLightBobSpeed += 1.0f;
            }
            break;
        case 8:
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugLightScaleAmount -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugLightScaleAmount += 0.1f;
            }
            break;
        case 9:
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugLightScaleSpeed -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugLightScaleSpeed += 0.1f;
            }
            break;
        case 10:
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugLightColorAmount -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugLightColorAmount += 0.1f;
            }
            break;
        case 11:
            if (gFieldPad->pressed & PAD_LEFT) {
                gDebugLightColorSpeed -= 0.1f;
            }
            if (gFieldPad->pressed & PAD_RIGHT) {
                gDebugLightColorSpeed += 0.1f;
            }
            break;
        }
    }
    gDebugLightPhase = gDebugLightPhase + 0.026179166666666667;
    if (gDebugLightPhase > 6.283) {
        gDebugLightPhase = 0.0f;
    }
    model = PartyMemberGet(0)->model;
    pos.x = model->pos[0] + gDebugLightOffsetX + gDebugLightRadiusX * cosf(gDebugLightPhase * gDebugLightOrbitSpeed);
    pos.z = model->pos[2] + gDebugLightOffsetZ + gDebugLightRadiusZ * sinf(gDebugLightPhase * gDebugLightOrbitSpeed);
    pos.y = model->pos[1] + gDebugLightOffsetY + gDebugLightRadiusY * sinf(gDebugLightPhase * gDebugLightBobSpeed);
    light = FldPointLightGet(3);
    light->flags |= 1;
    light->intensity[0] = sinf(gDebugLightScaleAmount * gDebugLightScaleSpeed) + 1.0f;
    light->pos[0] = pos.x;
    light->pos[1] = pos.y;
    light->pos[2] = pos.z;
    r = gDebugLightColorAmount * sinf(gDebugLightPhase * gDebugLightColorSpeed) + 1.0f;
    g = gDebugLightColorAmount * cosf(gDebugLightPhase * gDebugLightColorSpeed) + 1.0f;
    z = sinf(gDebugLightPhase * gDebugLightColorSpeed);
    LightSetColor(light, r, g, gDebugLightColorAmount * (z - cosf(gDebugLightPhase * gDebugLightColorSpeed)) + 1.0f);
    (*(void (**)(char *))njSetTextureSlot)(gDebugLightTexList);
    njSetTextureNum(0);
    gDebugLightSprite[0].x = pos.x;
    gDebugLightSprite[0].y = pos.y;
    gDebugLightSprite[0].z = pos.z;
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    (*(void (**)(NJS_VECTOR *, s32, s32))njDrawSprite3DSlot)(gDebugLightSprite, 0, 0x30);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 1);
    if (!(gFieldPad->held & PAD_X)) {
        DebugPuts((gDebugLightCursor + 5) | 0x10000, STR_0023BD78);
        DebugPrintf(0x20005, STR_0023BD80, gDebugLightOffsetX);
        DebugPrintf(0x20006, STR_0023BD90, gDebugLightOffsetY);
        DebugPrintf(0x20007, STR_0023BDA0, gDebugLightOffsetZ);
        DebugPrintf(0x20008, STR_0023BDB0, gDebugLightRadiusX);
        DebugPrintf(0x20009, STR_0023BDC0, gDebugLightRadiusZ);
        DebugPrintf(0x2000A, STR_0023BDD0, gDebugLightRadiusY);
        DebugPrintf(0x2000C, STR_0023BDE0, gDebugLightBobSpeed);
        DebugPrintf(0x2000B, STR_0023BDF0, gDebugLightOrbitSpeed);
        DebugPrintf(0x2000D, STR_0023BE00, gDebugLightScaleAmount);
        DebugPrintf(0x2000E, STR_0023BDE0, gDebugLightScaleSpeed);
        DebugPrintf(0x2000F, STR_0023BE10, gDebugLightColorAmount);
        DebugPrintf(0x20010, STR_0023BDE0, gDebugLightColorSpeed);
    }
}
