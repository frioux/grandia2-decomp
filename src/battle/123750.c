#include "common.h"
#include "slots.h"

extern void DrawViewSet(s32);
extern void EnvLightFadeUpdate();

void EnvLightUpdate(void) {
    EnvLightFadeUpdate();
    DrawViewSet(0);
}

typedef struct {
    u32 unk0[2];
    u32 held;
    u32 unkC;
    u32 pressed;
    u32 unk14[2];
    s16 stickX;
    s16 stickY;
    u32 unk20[5];
} Pad00123770;

typedef struct {
    f32 x, y, z;
} Vec00123770;

typedef struct {
    u32 flags;
    f32 strength;           /* +0x4 */
    Vec00123770 pos;        /* +0x8 */
    f32 colour[4];          /* +0x14 */
    f32 unk24;
    f32 unk28;
} Light00123770;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    Vec00123770 dir;        /* +0x3C */
} Ambient00123770;

typedef struct {
    s32 unk0[2];
    s32 unk8;
    s32 unkC;
    f32 unk10;
    s32 unk14;
    f32 unk18;
} Shadow00123770;

typedef struct {
    s64 a, b;
} __attribute__((packed)) Colour00123770;

typedef struct {
    Vec00123770 pos;
    f32 width;              /* +0xC */
    f32 height;             /* +0x10 */
    s32 unk14;
    void *texture;          /* +0x18 */
    void *unk1C;
} Sprite00123770;

typedef struct {
    u8 pad0[0x30];
    s32 yaw;                /* +0x30 */
} View00123770;

extern Pad00123770 btlPads[];
extern s32 btlDebugCursor;
extern s32 btlDebugUnit;
extern s32 btlDebugColumn;
extern Light00123770 btlLightSlots[];
extern Ambient00123770 btlLight;
extern Vec00123770 envShadowLightDir;
extern s32 btlLightSlotCount;
extern Shadow00123770 envShadowMatrix;
extern View00123770 btlCameraShot;
extern u8 btlFxTexList[];
extern char D_00167770[];
extern char D_00167788[];
extern char D_001677A0[];
extern char D_001677A8[];
extern char D_001677B0[];
extern char D_001677B8[];
extern char D_001677C8[];
extern char D_001677D8[];
extern char D_001677E8[];
extern char D_001677F8[];
extern char D_00167808[];
extern char D_00167818[];
extern char D_00167828[];
extern char D_00167838[];
extern char D_00167848[];
extern char D_00167858[];
extern char D_00167860[];
extern char D_00167868[];
extern char D_00167880[];
extern char D_00167890[];
extern char D_001678A0[];
extern char D_001678B0[];
extern char D_001678C0[];
extern char D_001678D0[];
extern void DbgBtlPrintCursor(s32, s32);
extern void DbgBtlPrintOnOff(s16, s32, s32);

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)njPrintSlot)
#define RENDER_STATE ((s32 (*)(s32, s32)) *(s32 *)njColorBlendingModeSlot)

/* The debug menu's pages for the sixteen point lights and the ambient light,
   which also draws a marker over each light. */
void DbgBtlEnvLightPage(void) {
    Sprite00123770 sprite;
    f32 colour[4];
    Light00123770 *light;
    Light00123770 *each;
    f32 step;
    f32 dx;
    f32 dz;
    s32 i;

    if (btlDebugUnit < 0x10) {
        light = &btlLightSlots[btlDebugUnit];
        if (btlPads[1].held & 0x200) {
            dx = njSin((s32)(((f32 (*)(f32, f32)) *(s32 *)atan2fSlot)(btlPads[1].stickY, btlPads[1].stickX) * 65536.0 / 6.283184) - btlCameraShot.yaw);
            dz = njCos((s32)(((f32 (*)(f32, f32)) *(s32 *)atan2fSlot)(btlPads[1].stickY, btlPads[1].stickX) * 65536.0 / 6.283184) - btlCameraShot.yaw);
            light->pos.x -= njSqrt(btlPads[1].stickY * btlPads[1].stickY + btlPads[1].stickX * btlPads[1].stickX) * dz * 0.0625f;
            light->pos.z -= njSqrt(btlPads[1].stickY * btlPads[1].stickY + btlPads[1].stickX * btlPads[1].stickX) * dx * 0.0625f;
        }
        if (btlPads[1].pressed & 0x10) {
            if (--btlDebugCursor < 0) {
                btlDebugCursor = 14;
            }
        } else if (btlPads[1].pressed & 0x20) {
            if (++btlDebugCursor >= 15) {
                btlDebugCursor = 0;
            }
        } else if (btlPads[1].pressed & 0xC0) {
            step = 1.0f;
            if (btlPads[1].held & 4) {
                step = 10.0f;
            }
            if (btlPads[1].pressed & 0x40) {
                step = -step;
            }
            switch (btlDebugCursor) {
            case 0:
                if (step < 0.0f) {
                    if (--btlDebugUnit < 0) {
                        btlDebugUnit = 0x10;
                    }
                } else {
                    if (++btlDebugUnit >= 0x11) {
                        btlDebugUnit = 0;
                    }
                }
                light = &btlLightSlots[btlDebugUnit];
                break;
            case 1:
                light->flags ^= 0x10000;
                if (light->flags & 0x10000) {
                    btlLightSlotCount++;
                } else {
                    btlLightSlotCount--;
                }
                break;
            case 2:
                light->flags ^= 0x20000;
                break;
            case 3:
                light->flags ^= 0x40000;
                break;
            case 4:
                light->strength += step * 0.01;
                if (light->strength < 0.0f) {
                    light->strength = 0.0f;
                } else if (light->strength > 1.0f) {
                    light->strength = 1.0f;
                }
                break;
            case 5:
                light->colour[0] += step * 0.01;
                break;
            case 6:
                light->colour[1] += step * 0.01;
                break;
            case 7:
                light->colour[2] += step * 0.01;
                break;
            case 8:
                light->colour[3] += step * 0.01;
                break;
            case 9:
                light->pos.x += step * 10.0f;
                break;
            case 10:
                light->pos.y += step * 10.0f;
                break;
            case 11:
                light->pos.z += step * 10.0f;
                break;
            case 12:
                light->unk24 += step * 10.0f;
                break;
            case 13:
                light->unk28 += step * 10.0f;
                break;
            case 14:
                if (0.0f < step) {
                    if (--btlDebugColumn < 0) {
                        btlDebugColumn = 11;
                    }
                } else {
                    if (++btlDebugColumn >= 12) {
                        btlDebugColumn = 0;
                    }
                }
                break;
            }
        }
        if ((btlPads[1].pressed & 4) && btlDebugCursor == 14 && btlDebugUnit < 0x10) {
            light->flags ^= 1 << btlDebugColumn;
        }
        if (btlDebugCursor < 9) {
            DbgBtlPrintCursor(1, btlDebugCursor + 9);
        } else {
            DbgBtlPrintCursor(0x14, btlDebugCursor + 1);
        }
        PRINT(0x30009, D_00167788, btlDebugUnit);
        PRINT(0x3000A, D_001677A0);
        DbgBtlPrintOnOff(9, 0xA, light->flags & 0x10000);
        PRINT(0x3000B, D_001677A8);
        DbgBtlPrintOnOff(0xA, 0xB, light->flags & 0x20000);
        PRINT(0x3000C, D_001677B0);
        DbgBtlPrintOnOff(0xA, 0xC, light->flags & 0x40000);
        PRINT(0x3000D, D_001677B8, light->strength);
        PRINT(0x3000E, D_001677C8, light->colour[0]);
        PRINT(0x3000F, D_001677D8, light->colour[1]);
        PRINT(0x30010, D_001677E8, light->colour[2]);
        PRINT(0x30011, D_001677F8, light->colour[3]);
        PRINT(0x16000A, D_00167808, light->pos.x);
        PRINT(0x16000B, D_00167818, light->pos.y);
        PRINT(0x16000C, D_00167828, light->pos.z);
        PRINT(0x16000D, D_00167838, light->unk24);
        PRINT(0x16000E, D_00167848, light->unk28);
        PRINT(0x16000F, D_00167858);
        ((s32 (*)(s32, s32, s32)) *(s32 *)njPrintBSlot)(0x1A000F, (u16)light->flags, 0xC);
        if (btlDebugCursor == 14) {
            PRINT(((0x25 - btlDebugColumn) << 16) | 0x10, D_00167860);
        }
    } else {
        if (btlPads[1].pressed & 0x10) {
            if (--btlDebugCursor < 0) {
                btlDebugCursor = 18;
            }
        } else if (btlPads[1].pressed & 0x20) {
            if (++btlDebugCursor >= 19) {
                btlDebugCursor = 0;
            }
        } else if (btlPads[1].pressed & 0xC0) {
            step = 1.0f;
            if (btlPads[1].held & 4) {
                step = 10.0f;
            }
            if (btlPads[1].pressed & 0x40) {
                step = -step;
            }
            switch (btlDebugCursor) {
            case 0:
                if (step < 0.0f) {
                    if (--btlDebugUnit < 0) {
                        btlDebugUnit = 0x10;
                    }
                } else {
                    if (++btlDebugUnit >= 0x11) {
                        btlDebugUnit = 0;
                    }
                }
                break;
            case 1:
                btlLight.unk4 += step * 0.01;
                if (btlLight.unk4 < 0.0f) {
                    btlLight.unk4 = 0.0f;
                } else if (btlLight.unk4 > 1.0f) {
                    btlLight.unk4 = 1.0f;
                }
                break;
            case 2:
                btlLight.unk20 += step * 0.01;
                break;
            case 3:
                btlLight.unk24 += step * 0.01;
                break;
            case 4:
                btlLight.unk28 += step * 0.01;
                break;
            case 5:
                btlLight.unk2C += step * 0.01;
                break;
            case 6:
                btlLight.unkC += step * 0.01;
                break;
            case 7:
                btlLight.unk0 += step * 0.01;
                if (btlLight.unk0 < 0.0f) {
                    btlLight.unk0 = 0.0f;
                } else if (btlLight.unk0 > 1.0f) {
                    btlLight.unk0 = 1.0f;
                }
                break;
            case 8:
                btlLight.unk10 += step * 0.01;
                break;
            case 9:
                btlLight.unk14 += step * 0.01;
                break;
            case 10:
                btlLight.unk18 += step * 0.01;
                break;
            case 11:
                btlLight.unk1C += step * 0.01;
                break;
            case 12:
                btlLight.unk8 += step * 0.01;
                break;
            case 13:
                btlLight.unk30 += step * 10.0f;
                break;
            case 14:
                btlLight.unk34 += step * 10.0f;
                break;
            case 15:
                btlLight.unk38 += step * 10.0f;
                break;
            case 16:
                envShadowLightDir.x += step * 0.01f;
                break;
            case 17:
                envShadowLightDir.y += step * 0.01f;
                break;
            case 18:
                envShadowLightDir.z += step * 0.01f;
                break;
            }
            btlLight.dir = envShadowLightDir;
            (*(void (**)(Vec00123770 *))njUnitVectorSlot)(&btlLight.dir);
            envShadowMatrix.unk10 = -btlLight.dir.x / btlLight.dir.y;
            envShadowMatrix.unk18 = -btlLight.dir.z / btlLight.dir.y;
        }
        if (btlDebugCursor < 7) {
            DbgBtlPrintCursor(1, btlDebugCursor + 9);
        } else {
            DbgBtlPrintCursor(0x14, btlDebugCursor + 3);
        }
        PRINT(0x30009, D_00167868);
        PRINT(0x3000A, D_001677B8, btlLight.unk4);
        PRINT(0x3000B, D_001677C8, btlLight.unk20);
        PRINT(0x3000C, D_001677D8, btlLight.unk24);
        PRINT(0x3000D, D_001677E8, btlLight.unk28);
        PRINT(0x3000E, D_001677F8, btlLight.unk2C);
        PRINT(0x3000F, D_00167880, btlLight.unkC);
        PRINT(0x160009, D_00167890);
        PRINT(0x16000A, D_001677B8, btlLight.unk0);
        PRINT(0x16000B, D_001677C8, btlLight.unk10);
        PRINT(0x16000C, D_001677D8, btlLight.unk14);
        PRINT(0x16000D, D_001677E8, btlLight.unk18);
        PRINT(0x16000E, D_001677F8, btlLight.unk1C);
        PRINT(0x16000F, D_00167880, btlLight.unk8);
        PRINT(0x160010, D_00167808, btlLight.unk30);
        PRINT(0x160011, D_00167818, btlLight.unk34);
        PRINT(0x160012, D_00167828, btlLight.unk38);
        PRINT(0x160013, D_001678A0, envShadowLightDir.x);
        PRINT(0x160014, D_001678B0, envShadowLightDir.y);
        PRINT(0x160015, D_001678C0, envShadowLightDir.z);
    }
    PRINT(0x10007, D_001678D0);
    sprite.width = 1.0f;
    sprite.unk14 = 0;
    sprite.texture = btlFxTexList;
    sprite.unk1C = D_00167770;
    sprite.height = 1.0f;
    each = btlLightSlots;
    ((void (*)(s32, s32)) *(s32 *)njColorBlendingModeSlot)(0, 8);
    RENDER_STATE(1, 0xA);
    for (i = 0; i < 0x10; i++, each++) {
        if ((each->flags & 0x10000) && each->strength > 0.0f) {
            *(Colour00123770 *)colour = *(Colour00123770 *)each->colour;
            colour[0] *= each->strength;
            njSetConstantMaterial(colour);
            sprite.pos = each->pos;
            njDrawSprite3D(&sprite, 0, 0x32);
        }
    }
    colour[3] = 1.0f;
    colour[2] = 1.0f;
    colour[1] = 1.0f;
    colour[0] = 1.0f;
    njSetConstantMaterial(colour);
    ((void (*)(s32, s32)) *(s32 *)njColorBlendingModeSlot)(0, 8);
    ((void (*)(s32, s32)) *(s32 *)njColorBlendingModeSlot)(1, 6);
}
