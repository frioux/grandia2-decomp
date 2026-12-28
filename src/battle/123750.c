#include "common.h"

extern void DrawViewSet(s32);
extern void func_00123650();

void func_00123750(void) {
    func_00123650();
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

extern Pad00123770 D_00161808[];
extern s32 D_00164B2C;
extern s32 D_00164B30;
extern s32 D_00164B38;
extern Light00123770 D_00164B98[];
extern Ambient00123770 D_00164B50;
extern Vec00123770 D_16D750;
extern s32 D_0016D74C;
extern Shadow00123770 D_00164E58;
extern View00123770 D_001656E8;
extern u8 D_00161AC0[];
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
extern void func_0010E350(s32, s32);
extern void func_0010E3A8(s16, s32, s32);

#define PRINT ((s32 (*)(s32, const char *, ...)) *(s32 *)0x100810)
#define RENDER_STATE ((s32 (*)(s32, s32)) *(s32 *)0x100588)

/* The debug menu's pages for the sixteen point lights and the ambient light,
   which also draws a marker over each light. */
void func_00123770(void) {
    Sprite00123770 sprite;
    f32 colour[4];
    Light00123770 *light;
    Light00123770 *each;
    f32 step;
    f32 dx;
    f32 dz;
    s32 i;

    if (D_00164B30 < 0x10) {
        light = &D_00164B98[D_00164B30];
        if (D_00161808[1].held & 0x200) {
            dx = (*(f32 (**)(s32))0x100A44)((s32)(((f32 (*)(f32, f32)) *(s32 *)0x10190C)(D_00161808[1].stickY, D_00161808[1].stickX) * 65536.0 / 6.283184) - D_001656E8.yaw);
            dz = (*(f32 (**)(s32))0x100598)((s32)(((f32 (*)(f32, f32)) *(s32 *)0x10190C)(D_00161808[1].stickY, D_00161808[1].stickX) * 65536.0 / 6.283184) - D_001656E8.yaw);
            light->pos.x -= (*(f32 (**)(f32))0x100A4C)(D_00161808[1].stickY * D_00161808[1].stickY + D_00161808[1].stickX * D_00161808[1].stickX) * dz * 0.0625f;
            light->pos.z -= (*(f32 (**)(f32))0x100A4C)(D_00161808[1].stickY * D_00161808[1].stickY + D_00161808[1].stickX * D_00161808[1].stickX) * dx * 0.0625f;
        }
        if (D_00161808[1].pressed & 0x10) {
            if (--D_00164B2C < 0) {
                D_00164B2C = 14;
            }
        } else if (D_00161808[1].pressed & 0x20) {
            if (++D_00164B2C >= 15) {
                D_00164B2C = 0;
            }
        } else if (D_00161808[1].pressed & 0xC0) {
            step = 1.0f;
            if (D_00161808[1].held & 4) {
                step = 10.0f;
            }
            if (D_00161808[1].pressed & 0x40) {
                step = -step;
            }
            switch (D_00164B2C) {
            case 0:
                if (step < 0.0f) {
                    if (--D_00164B30 < 0) {
                        D_00164B30 = 0x10;
                    }
                } else {
                    if (++D_00164B30 >= 0x11) {
                        D_00164B30 = 0;
                    }
                }
                light = &D_00164B98[D_00164B30];
                break;
            case 1:
                light->flags ^= 0x10000;
                if (light->flags & 0x10000) {
                    D_0016D74C++;
                } else {
                    D_0016D74C--;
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
                    if (--D_00164B38 < 0) {
                        D_00164B38 = 11;
                    }
                } else {
                    if (++D_00164B38 >= 12) {
                        D_00164B38 = 0;
                    }
                }
                break;
            }
        }
        if ((D_00161808[1].pressed & 4) && D_00164B2C == 14 && D_00164B30 < 0x10) {
            light->flags ^= 1 << D_00164B38;
        }
        if (D_00164B2C < 9) {
            func_0010E350(1, D_00164B2C + 9);
        } else {
            func_0010E350(0x14, D_00164B2C + 1);
        }
        PRINT(0x30009, D_00167788, D_00164B30);
        PRINT(0x3000A, D_001677A0);
        func_0010E3A8(9, 0xA, light->flags & 0x10000);
        PRINT(0x3000B, D_001677A8);
        func_0010E3A8(0xA, 0xB, light->flags & 0x20000);
        PRINT(0x3000C, D_001677B0);
        func_0010E3A8(0xA, 0xC, light->flags & 0x40000);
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
        ((s32 (*)(s32, s32, s32)) *(s32 *)0x100814)(0x1A000F, (u16)light->flags, 0xC);
        if (D_00164B2C == 14) {
            PRINT(((0x25 - D_00164B38) << 16) | 0x10, D_00167860);
        }
    } else {
        if (D_00161808[1].pressed & 0x10) {
            if (--D_00164B2C < 0) {
                D_00164B2C = 18;
            }
        } else if (D_00161808[1].pressed & 0x20) {
            if (++D_00164B2C >= 19) {
                D_00164B2C = 0;
            }
        } else if (D_00161808[1].pressed & 0xC0) {
            step = 1.0f;
            if (D_00161808[1].held & 4) {
                step = 10.0f;
            }
            if (D_00161808[1].pressed & 0x40) {
                step = -step;
            }
            switch (D_00164B2C) {
            case 0:
                if (step < 0.0f) {
                    if (--D_00164B30 < 0) {
                        D_00164B30 = 0x10;
                    }
                } else {
                    if (++D_00164B30 >= 0x11) {
                        D_00164B30 = 0;
                    }
                }
                break;
            case 1:
                D_00164B50.unk4 += step * 0.01;
                if (D_00164B50.unk4 < 0.0f) {
                    D_00164B50.unk4 = 0.0f;
                } else if (D_00164B50.unk4 > 1.0f) {
                    D_00164B50.unk4 = 1.0f;
                }
                break;
            case 2:
                D_00164B50.unk20 += step * 0.01;
                break;
            case 3:
                D_00164B50.unk24 += step * 0.01;
                break;
            case 4:
                D_00164B50.unk28 += step * 0.01;
                break;
            case 5:
                D_00164B50.unk2C += step * 0.01;
                break;
            case 6:
                D_00164B50.unkC += step * 0.01;
                break;
            case 7:
                D_00164B50.unk0 += step * 0.01;
                if (D_00164B50.unk0 < 0.0f) {
                    D_00164B50.unk0 = 0.0f;
                } else if (D_00164B50.unk0 > 1.0f) {
                    D_00164B50.unk0 = 1.0f;
                }
                break;
            case 8:
                D_00164B50.unk10 += step * 0.01;
                break;
            case 9:
                D_00164B50.unk14 += step * 0.01;
                break;
            case 10:
                D_00164B50.unk18 += step * 0.01;
                break;
            case 11:
                D_00164B50.unk1C += step * 0.01;
                break;
            case 12:
                D_00164B50.unk8 += step * 0.01;
                break;
            case 13:
                D_00164B50.unk30 += step * 10.0f;
                break;
            case 14:
                D_00164B50.unk34 += step * 10.0f;
                break;
            case 15:
                D_00164B50.unk38 += step * 10.0f;
                break;
            case 16:
                D_16D750.x += step * 0.01f;
                break;
            case 17:
                D_16D750.y += step * 0.01f;
                break;
            case 18:
                D_16D750.z += step * 0.01f;
                break;
            }
            D_00164B50.dir = D_16D750;
            (*(void (**)(Vec00123770 *))0x100AA4)(&D_00164B50.dir);
            D_00164E58.unk10 = -D_00164B50.dir.x / D_00164B50.dir.y;
            D_00164E58.unk18 = -D_00164B50.dir.z / D_00164B50.dir.y;
        }
        if (D_00164B2C < 7) {
            func_0010E350(1, D_00164B2C + 9);
        } else {
            func_0010E350(0x14, D_00164B2C + 3);
        }
        PRINT(0x30009, D_00167868);
        PRINT(0x3000A, D_001677B8, D_00164B50.unk4);
        PRINT(0x3000B, D_001677C8, D_00164B50.unk20);
        PRINT(0x3000C, D_001677D8, D_00164B50.unk24);
        PRINT(0x3000D, D_001677E8, D_00164B50.unk28);
        PRINT(0x3000E, D_001677F8, D_00164B50.unk2C);
        PRINT(0x3000F, D_00167880, D_00164B50.unkC);
        PRINT(0x160009, D_00167890);
        PRINT(0x16000A, D_001677B8, D_00164B50.unk0);
        PRINT(0x16000B, D_001677C8, D_00164B50.unk10);
        PRINT(0x16000C, D_001677D8, D_00164B50.unk14);
        PRINT(0x16000D, D_001677E8, D_00164B50.unk18);
        PRINT(0x16000E, D_001677F8, D_00164B50.unk1C);
        PRINT(0x16000F, D_00167880, D_00164B50.unk8);
        PRINT(0x160010, D_00167808, D_00164B50.unk30);
        PRINT(0x160011, D_00167818, D_00164B50.unk34);
        PRINT(0x160012, D_00167828, D_00164B50.unk38);
        PRINT(0x160013, D_001678A0, D_16D750.x);
        PRINT(0x160014, D_001678B0, D_16D750.y);
        PRINT(0x160015, D_001678C0, D_16D750.z);
    }
    PRINT(0x10007, D_001678D0);
    sprite.width = 1.0f;
    sprite.unk14 = 0;
    sprite.texture = D_00161AC0;
    sprite.unk1C = D_00167770;
    sprite.height = 1.0f;
    each = D_00164B98;
    ((void (*)(s32, s32)) *(s32 *)0x100588)(0, 8);
    RENDER_STATE(1, 0xA);
    for (i = 0; i < 0x10; i++, each++) {
        if ((each->flags & 0x10000) && each->strength > 0.0f) {
            *(Colour00123770 *)colour = *(Colour00123770 *)each->colour;
            colour[0] *= each->strength;
            (*(void (**)(f32 *))0x100980)(colour);
            sprite.pos = each->pos;
            (*(void (**)(Sprite00123770 *, s32, s32))0x100618)(&sprite, 0, 0x32);
        }
    }
    colour[3] = 1.0f;
    colour[2] = 1.0f;
    colour[1] = 1.0f;
    colour[0] = 1.0f;
    (*(void (**)(f32 *))0x100980)(colour);
    ((void (*)(s32, s32)) *(s32 *)0x100588)(0, 8);
    ((void (*)(s32, s32)) *(s32 *)0x100588)(1, 6);
}
