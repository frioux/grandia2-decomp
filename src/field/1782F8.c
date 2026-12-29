#include "common.h"
#include "field_light.h"
#include "field_debug.h"
#include "slots.h"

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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    u8 pad0[8];
    Vec3 pos;
} Model;

typedef struct {
    u8 pad0[0x24];
    Model *model;
} Member;

typedef struct {
    u8 pad0[3];
    u8 flags;
    Vec3 pos;
    u8 pad10[0x2C];
    f32 scale;
} Light;

extern s32 gDebugLightTextureLoaded;
extern s32 gDebugLightCursor;
extern char gDebugLightTexList[];
extern Vec3 gDebugLightSprite[];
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

Member *PartyMemberGet(s32 index);
Light *FldPointLightGet(s32 type);
void LightSetColor(Light *light, f32 x, f32 y, f32 z);


void DebugLightTestPage(void) {
    Vec3 pos;
    Model *model;
    Light *light;
    f32 x;
    f32 y;
    f32 z;

    if (gFieldPad->held & 0x200) {
        if (gFieldPad->pressed & 0x10) {
            gDebugLightCursor--;
        }
        if (gFieldPad->pressed & 0x20) {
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
    if (gFieldPad->held & 0x200) {
        switch (gDebugLightCursor) {
        case 0:
            if (gFieldPad->held & 0x40) {
                gDebugLightOffsetX -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                gDebugLightOffsetX += 10.0f;
            }
            break;
        case 1:
            if (gFieldPad->held & 0x40) {
                gDebugLightOffsetY -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                gDebugLightOffsetY += 10.0f;
            }
            break;
        case 2:
            if (gFieldPad->held & 0x40) {
                gDebugLightOffsetZ -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                gDebugLightOffsetZ += 10.0f;
            }
            break;
        case 3:
            if (gFieldPad->held & 0x40) {
                gDebugLightRadiusX -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                gDebugLightRadiusX += 10.0f;
            }
            break;
        case 4:
            if (gFieldPad->held & 0x40) {
                gDebugLightRadiusZ -= 10.0f;
            }
            if (gFieldPad->held & 0x80) {
                gDebugLightRadiusZ += 10.0f;
            }
            break;
        case 5:
            if (gFieldPad->held & 0x40) {
                gDebugLightRadiusY -= 1.0f;
            }
            if (gFieldPad->held & 0x80) {
                gDebugLightRadiusY += 1.0f;
            }
            break;
        case 6:
            if (gFieldPad->pressed & 0x40) {
                gDebugLightOrbitSpeed -= 1.0f;
            }
            if (gFieldPad->pressed & 0x80) {
                gDebugLightOrbitSpeed += 1.0f;
            }
            break;
        case 7:
            if (gFieldPad->held & 0x40) {
                gDebugLightBobSpeed -= 1.0f;
            }
            if (gFieldPad->held & 0x80) {
                gDebugLightBobSpeed += 1.0f;
            }
            break;
        case 8:
            if (gFieldPad->pressed & 0x40) {
                gDebugLightScaleAmount -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                gDebugLightScaleAmount += 0.1f;
            }
            break;
        case 9:
            if (gFieldPad->pressed & 0x40) {
                gDebugLightScaleSpeed -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                gDebugLightScaleSpeed += 0.1f;
            }
            break;
        case 10:
            if (gFieldPad->pressed & 0x40) {
                gDebugLightColorAmount -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
                gDebugLightColorAmount += 0.1f;
            }
            break;
        case 11:
            if (gFieldPad->pressed & 0x40) {
                gDebugLightColorSpeed -= 0.1f;
            }
            if (gFieldPad->pressed & 0x80) {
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
    pos.x = model->pos.x + gDebugLightOffsetX + gDebugLightRadiusX * cosf(gDebugLightPhase * gDebugLightOrbitSpeed);
    pos.z = model->pos.z + gDebugLightOffsetZ + gDebugLightRadiusZ * sinf(gDebugLightPhase * gDebugLightOrbitSpeed);
    pos.y = model->pos.y + gDebugLightOffsetY + gDebugLightRadiusY * sinf(gDebugLightPhase * gDebugLightBobSpeed);
    light = FldPointLightGet(3);
    light->flags |= 1;
    light->scale = sinf(gDebugLightScaleAmount * gDebugLightScaleSpeed) + 1.0f;
    light->pos.x = pos.x;
    light->pos.y = pos.y;
    light->pos.z = pos.z;
    x = gDebugLightColorAmount * sinf(gDebugLightPhase * gDebugLightColorSpeed) + 1.0f;
    y = gDebugLightColorAmount * cosf(gDebugLightPhase * gDebugLightColorSpeed) + 1.0f;
    z = sinf(gDebugLightPhase * gDebugLightColorSpeed);
    LightSetColor(light, x, y, gDebugLightColorAmount * (z - cosf(gDebugLightPhase * gDebugLightColorSpeed)) + 1.0f);
    (*(void (**)(char *))njSetTextureSlot)(gDebugLightTexList);
    njSetTextureNum(0);
    gDebugLightSprite[0].x = pos.x;
    gDebugLightSprite[0].y = pos.y;
    gDebugLightSprite[0].z = pos.z;
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 10);
    (*(void (**)(Vec3 *, s32, s32))njDrawSprite3DSlot)(gDebugLightSprite, 0, 0x30);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 1);
    if (!(gFieldPad->held & 0x400)) {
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
