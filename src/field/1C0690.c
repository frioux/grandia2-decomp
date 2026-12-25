#include "common.h"
#include "field_menu.h"

#define njCos (*(f32 (**)(s32))0x100A44)

extern void func_00222518(f32 *a, f32 *b);
extern void func_001C0248(void);

/* steps the wheel: drops it into view, then eases its angles to rest */
void func_001C0690(void) {
    MenuWheel *wheel = &D_00237938;
    f32 unused;
    f32 fade;

    if (wheel->state != 0) {
        func_00222518(&unused, &fade);
        if (fade == 0.0f) {
            func_001C0248();
        }
    }
    if (wheel->state != 0x10) {
        return;
    }
    if (wheel->unk4 < 0x10) {
        wheel->unk34 = (1.0f - njCos(wheel->unk4 << 10)) * -240.0f + 160.0f;
        wheel->unk4++;
    } else {
        wheel->unk2C += 0.0125f;
        wheel->unk34 = 160.0f;
        if (wheel->unk2C > 0.8f) {
            wheel->unk2C = 0.0f;
        }
    }
    if (wheel->turn != 0) {
        if ((u32)(wheel->turn + 0x200) <= 0x400) {
            if (wheel->page < 2) {
                wheel->unk28 = wheel->choice << 14;
            } else {
                wheel->unk28 = ((wheel->choice - 2) & 3) << 14;
            }
            wheel->turn = 0;
            if (wheel->spin == 0) {
                wheel->unk2C = -0.05f;
            }
        } else if (wheel->turn > 0) {
            if (wheel->turn > 0x1800) {
                wheel->turn -= 0x800;
                wheel->unk28 += 0x800;
            } else if (wheel->turn > 0x1000) {
                wheel->turn -= 0x600;
                wheel->unk28 += 0x600;
            } else if (wheel->turn > 0x600) {
                wheel->turn -= 0x400;
                wheel->unk28 += 0x400;
            } else {
                wheel->turn -= 0x200;
                wheel->unk28 += 0x200;
            }
        } else {
            if (wheel->turn < -0x1800) {
                wheel->turn += 0x800;
                wheel->unk28 -= 0x800;
            } else if (wheel->turn < -0x1000) {
                wheel->turn += 0x600;
                wheel->unk28 -= 0x600;
            } else if (wheel->turn < -0x600) {
                wheel->turn += 0x400;
                wheel->unk28 -= 0x400;
            } else {
                wheel->turn += 0x200;
                wheel->unk28 -= 0x200;
            }
        }
    }
    if (wheel->spin != 0) {
        if ((u32)(wheel->spin + 0x200) <= 0x400) {
            switch (wheel->page) {
            case 0:
                wheel->base = 0;
                break;
            case 1:
                wheel->base = 0x2020;
                break;
            case 2:
                wheel->base = 0x8000;
                break;
            case 3:
                wheel->base = -0x5FE0;
                break;
            }
            wheel->spin = 0;
            if (wheel->turn == 0) {
                wheel->unk2C = -0.05f;
            }
        } else if (wheel->spin > 0) {
            if (wheel->spin > 0x1800) {
                wheel->spin -= 0x800;
                wheel->base += 0x800;
            } else if (wheel->spin > 0x1000) {
                wheel->spin -= 0x600;
                wheel->base += 0x600;
            } else if (wheel->spin > 0x600) {
                wheel->spin -= 0x400;
                wheel->base += 0x400;
            } else {
                wheel->spin -= 0x200;
                wheel->base += 0x200;
            }
        } else {
            if (wheel->spin < -0x1800) {
                wheel->spin += 0x800;
                wheel->base -= 0x800;
            } else if (wheel->spin < -0x1000) {
                wheel->spin += 0x600;
                wheel->base -= 0x600;
            } else if (wheel->spin < -0x600) {
                wheel->spin += 0x400;
                wheel->base -= 0x400;
            } else {
                wheel->spin += 0x200;
                wheel->base -= 0x200;
            }
        }
    }
}
