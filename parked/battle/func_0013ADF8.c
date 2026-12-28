/* Parked: score 245. The command menu's update (camera, spin, zoom); one branch pair is laid out differently. */
#include "common.h"
#include "slots.h"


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

extern Menu *btlTargetMenu;
extern Menu *D_001703A8;
extern Menu *D_001703B0;
extern s32 btlPhase;
extern s32 btlActingUnit;
extern Actor btlUnits[];
extern Pad btlPads;
extern Flags btlOptions;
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

    if (btlTargetMenu == 0) {
        if (btlPhase != 0x80) {
            return;
        }
        if (gSpecialBattle >= 0x65) {
            return;
        }
        if (btlActingUnit < 4 && btlUnits[btlActingUnit].unk48 == 0x81) {
            return;
        }
        if (btlPads.held & 0x200) {
            if (btlOptions.options == 0x11) {
                btlOptions.options &= 0xEF;
                func_00126508();
            } else {
                btlOptions.options = 0x11;
            }
        }
        if (btlOptions.options & 0x10) {
            Actor *actor = btlUnits;

            if (btlPads.held & 2) {
                btlOptions.options &= 0xEF;
            }
            for (i = 0; i < 4; i++, actor++) {
                if (actor->unk48 >= 0x40 && actor->unk1E8 == 0) {
                    break;
                }
            }
            if (i < 4 && !(btlOptions.options & 0xF)) {
                return;
            }
            func_00126508();
            return;
        }
    } else {
        func_0013A110();
        if (btlTargetMenu == 0) {
            return;
        }
        do {
            if (btlPads.pressed & 0x400) {
                if (btlTargetMenu->camera <= 0x1FFFF) {
                    CameraStart(6, 0x40, 0, 0);
                    btlTargetMenu->camera += 0x20000;
                }
            } else if (btlPads.released & 0x400) {
                btlTargetMenu->camera &= 0xFFF;
            }
        } while (0);
        if (btlTargetMenu->camera <= 0xFFFF) {
            switch (btlTargetMenu->camera) {
                case 2:
                    CameraStart(2, 0x40, (s32)btlTargetMenu->unit, 0);
                    break;
                case 3:
                    CameraStart(3, 0x40, (s32)btlTargetMenu->unit, 0);
                    break;
                case 8:
                    CameraStart(8, 0x40, (s32)btlTargetMenu->unit, 0);
                    break;
                case 0:
                    CameraStart(0, 0x40, (s32)btlTargetMenu->unit, BtlCmdMenuPointCamCb);
                    break;
            }
            btlTargetMenu->camera += 0x10000;
        }
        if (btlTargetMenu->state == 0x10) {
            if (btlTargetMenu->time < 0x10) {
                f32 t = 1.0f - njSin(btlTargetMenu->time << 10);

                btlTargetMenu->time++;
                btlTargetMenu->y = t * -240.0f + 180.0f;
            } else {
                btlTargetMenu->y = 180.0f;
                btlTargetMenu->scroll += 0.25f;
                if (btlTargetMenu->scroll > 16.0f) {
                    btlTargetMenu->scroll = 0;
                }
            }
            if (btlTargetMenu->spin != 0) {
                if ((u32)(btlTargetMenu->spin + 0x200) < 0x401) {
                    do {
                    } while (0);
                    btlTargetMenu->angle = (btlTargetMenu->kind < 2 ? btlTargetMenu->index : (btlTargetMenu->kind - 2) & 3) << 14;
                    btlTargetMenu->spin = 0;
                    if (btlTargetMenu->rotate == 0) {
                        btlTargetMenu->scroll = -1.0f;
                    }
                } else {
                    Turn(&btlTargetMenu->spin, &btlTargetMenu->angle);
                }
            }
            if (btlTargetMenu->rotate != 0) {
                if ((u32)(btlTargetMenu->rotate + 0x200) < 0x401) {
                    switch (btlTargetMenu->kind) {
                        case 0:
                            btlTargetMenu->target = 0;
                            break;
                        case 1:
                            btlTargetMenu->target = 0x2020;
                            break;
                        case 2:
                            btlTargetMenu->target = 0x8000;
                            break;
                        case 3:
                            btlTargetMenu->target = -0x5FE0;
                            break;
                    }
                    btlTargetMenu->rotate = 0;
                    if (btlTargetMenu->spin == 0) {
                        btlTargetMenu->scroll = -1.0f;
                    }
                } else {
                    Turn(&btlTargetMenu->rotate, &btlTargetMenu->target);
                }
            }
        }
        if (btlTargetMenu->state & 0x40) {
            if (btlUnits[btlTargetMenu->unit->unk58].unk0 < 4) {
                D_001703A8->unit = (Unit *)((u8 *)D_001703A8->unit + 0x200);
            } else {
                D_001703B0->unit = (Unit *)((u8 *)D_001703B0->unit - 0x200);
            }
        }
        switch (btlTargetMenu->phase) {
            case 1:
                btlTargetMenu->zoom += (1.3f - btlTargetMenu->zoom) * 0.1f;
                if (btlTargetMenu->zoom > 1.2f) {
                    btlTargetMenu->phase = 2;
                }
                btlTargetMenu->alpha += 0.0625f;
                if (btlTargetMenu->alpha > 1.0f) {
                    btlTargetMenu->alpha = 1.0f;
                }
                break;
            case 2:
                btlTargetMenu->zoom -= (1.3f - btlTargetMenu->zoom) * 0.1f;
                if (btlTargetMenu->zoom < 1.0f) {
                    btlTargetMenu->zoom = 1.0f;
                    btlTargetMenu->phase = 3;
                }
                break;
            case 4:
                btlTargetMenu->alpha -= 0.125f;
                btlTargetMenu->zoom += 0.1f;
                if (btlTargetMenu->alpha < 0.0f) {
                    btlTargetMenu->alpha = 0.0f;
                    btlTargetMenu->phase = 0;
                }
                break;
        }
    }
}
