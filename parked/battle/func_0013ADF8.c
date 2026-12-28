/* Parked: score 245. The command menu's update (camera, spin, zoom); one branch pair is laid out differently. */
#include "common.h"

#define SIN (*(f32 (**)(s32))0x100A44)

typedef struct {
    u8 unk0[0x18];
    s32 unk18;
    u8 unk1C[0x3C];
    s32 unk58;
} Unit;

typedef struct {
    s32 state;
    s32 time;
    s32 kind;
    s32 index;
    u8 unk10[8];
    Unit *unit;
    s32 rotate;
    s32 target;
    s32 spin;
    s32 angle;
    f32 scroll;
    u8 unk30[4];
    f32 y;
    u8 unk38[4];
    s32 camera;
    u8 unk40[0x38];
    s32 phase;
    u8 unk7C[8];
    f32 zoom;
    f32 alpha;
} Menu;

typedef struct {
    s32 unk0;
    u8 unk4[0x44];
    s32 unk48;
    u8 unk4C[0x19C];
    s32 unk1E8;
    u8 unk1EC[0x68];
} Actor;

typedef struct {
    u8 unk0[8];
    s32 pressed;
    u8 unkC[4];
    s32 held;
    s32 released;
} Pad;

typedef struct {
    u8 unk0[0x23];
    s8 options;
} Flags;

extern Menu *D_001703A0;
extern Menu *D_001703A8;
extern Menu *D_001703B0;
extern s32 D_00165640;
extern s32 D_00165648;
extern Actor D_00161B18[];
extern Pad D_00161808;
extern Flags D_00164F50;
extern s32 gSpecialBattle;
extern void func_00126508(void);
extern void func_0013A110(void);
extern void BtlCmdMenuPointCamCb(void);
extern void CameraStart(s32, s32, s32, void (*)(void));

static inline void Turn(s32 *remaining, s32 *angle) {
    s32 value = *remaining;

    if (value > 0) {
        if (value > 0x1800) {
            *remaining = value - 0x800;
            *angle += 0x800;
        } else if (value > 0x1000) {
            *remaining = value - 0x600;
            *angle += 0x600;
        } else if (value > 0x600) {
            *remaining = value - 0x400;
            *angle += 0x400;
        } else {
            *remaining = value - 0x200;
            *angle += 0x200;
        }
    } else {
        if (value < -0x1800) {
            *remaining = value + 0x800;
            *angle -= 0x800;
        } else if (value < -0x1000) {
            *remaining = value + 0x600;
            *angle -= 0x600;
        } else if (value < -0x600) {
            *remaining = value + 0x400;
            *angle -= 0x400;
        } else {
            *remaining = value + 0x200;
            *angle -= 0x200;
        }
    }
}

void func_0013ADF8(void) {
    s32 i;

    if (D_001703A0 == 0) {
        if (D_00165640 != 0x80) {
            return;
        }
        if (gSpecialBattle >= 0x65) {
            return;
        }
        if (D_00165648 < 4 && D_00161B18[D_00165648].unk48 == 0x81) {
            return;
        }
        if (D_00161808.held & 0x200) {
            if (D_00164F50.options == 0x11) {
                D_00164F50.options &= 0xEF;
                func_00126508();
            } else {
                D_00164F50.options = 0x11;
            }
        }
        if (D_00164F50.options & 0x10) {
            Actor *actor = D_00161B18;

            if (D_00161808.held & 2) {
                D_00164F50.options &= 0xEF;
            }
            for (i = 0; i < 4; i++, actor++) {
                if (actor->unk48 >= 0x40 && actor->unk1E8 == 0) {
                    break;
                }
            }
            if (i < 4 && !(D_00164F50.options & 0xF)) {
                return;
            }
            func_00126508();
            return;
        }
    } else {
        func_0013A110();
        if (D_001703A0 == 0) {
            return;
        }
        do {
            if (D_00161808.pressed & 0x400) {
                if (D_001703A0->camera <= 0x1FFFF) {
                    CameraStart(6, 0x40, 0, 0);
                    D_001703A0->camera += 0x20000;
                }
            } else if (D_00161808.released & 0x400) {
                D_001703A0->camera &= 0xFFF;
            }
        } while (0);
        if (D_001703A0->camera <= 0xFFFF) {
            switch (D_001703A0->camera) {
                case 2:
                    CameraStart(2, 0x40, (s32)D_001703A0->unit, 0);
                    break;
                case 3:
                    CameraStart(3, 0x40, (s32)D_001703A0->unit, 0);
                    break;
                case 8:
                    CameraStart(8, 0x40, (s32)D_001703A0->unit, 0);
                    break;
                case 0:
                    CameraStart(0, 0x40, (s32)D_001703A0->unit, BtlCmdMenuPointCamCb);
                    break;
            }
            D_001703A0->camera += 0x10000;
        }
        if (D_001703A0->state == 0x10) {
            if (D_001703A0->time < 0x10) {
                f32 t = 1.0f - SIN(D_001703A0->time << 10);

                D_001703A0->time++;
                D_001703A0->y = t * -240.0f + 180.0f;
            } else {
                D_001703A0->y = 180.0f;
                D_001703A0->scroll += 0.25f;
                if (D_001703A0->scroll > 16.0f) {
                    D_001703A0->scroll = 0;
                }
            }
            if (D_001703A0->spin != 0) {
                if ((u32)(D_001703A0->spin + 0x200) < 0x401) {
                    do {
                    } while (0);
                    D_001703A0->angle = (D_001703A0->kind < 2 ? D_001703A0->index : (D_001703A0->kind - 2) & 3) << 14;
                    D_001703A0->spin = 0;
                    if (D_001703A0->rotate == 0) {
                        D_001703A0->scroll = -1.0f;
                    }
                } else {
                    Turn(&D_001703A0->spin, &D_001703A0->angle);
                }
            }
            if (D_001703A0->rotate != 0) {
                if ((u32)(D_001703A0->rotate + 0x200) < 0x401) {
                    switch (D_001703A0->kind) {
                        case 0:
                            D_001703A0->target = 0;
                            break;
                        case 1:
                            D_001703A0->target = 0x2020;
                            break;
                        case 2:
                            D_001703A0->target = 0x8000;
                            break;
                        case 3:
                            D_001703A0->target = -0x5FE0;
                            break;
                    }
                    D_001703A0->rotate = 0;
                    if (D_001703A0->spin == 0) {
                        D_001703A0->scroll = -1.0f;
                    }
                } else {
                    Turn(&D_001703A0->rotate, &D_001703A0->target);
                }
            }
        }
        if (D_001703A0->state & 0x40) {
            if (D_00161B18[D_001703A0->unit->unk58].unk0 < 4) {
                D_001703A8->unit = (Unit *)((u8 *)D_001703A8->unit + 0x200);
            } else {
                D_001703B0->unit = (Unit *)((u8 *)D_001703B0->unit - 0x200);
            }
        }
        switch (D_001703A0->phase) {
            case 1:
                D_001703A0->zoom += (1.3f - D_001703A0->zoom) * 0.1f;
                if (D_001703A0->zoom > 1.2f) {
                    D_001703A0->phase = 2;
                }
                D_001703A0->alpha += 0.0625f;
                if (D_001703A0->alpha > 1.0f) {
                    D_001703A0->alpha = 1.0f;
                }
                break;
            case 2:
                D_001703A0->zoom -= (1.3f - D_001703A0->zoom) * 0.1f;
                if (D_001703A0->zoom < 1.0f) {
                    D_001703A0->zoom = 1.0f;
                    D_001703A0->phase = 3;
                }
                break;
            case 4:
                D_001703A0->alpha -= 0.125f;
                D_001703A0->zoom += 0.1f;
                if (D_001703A0->alpha < 0.0f) {
                    D_001703A0->alpha = 0.0f;
                    D_001703A0->phase = 0;
                }
                break;
        }
    }
}
