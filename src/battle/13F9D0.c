#include "common.h"

#define SLOT(type, address) ((type)*(s32 *)(address))

typedef struct {
    u8 unk0[8];
    f32 width;
    f32 x;
    f32 scale;
    u8 unk14[0x18];
} Box;

typedef struct {
    u32 state;
    u8 unk4[4];
    s32 timer;
    f32 slide;
    u8 unk10[8];
    s32 unk18;
    f32 fade;
    s32 age;
    u8 unk24[0x128 - 0x24];
    Box left;
    Box right;
} Panel;

extern Panel *btlUnitInfo;
extern void BtlCmdListBuild(void);
extern void BtlCmdListTextRender(void);

void BtlUnitInfoUpdate(void) {
    Panel *panel = btlUnitInfo;
    Box *left;
    Box *right;

    if (panel == 0) {
        return;
    }
    left = &panel->left;
    right = &panel->right;
    switch (panel->state) {
    case 0:
        panel->unk18 = 0;
        panel->state++;
        panel->fade = 0.0f;
        panel->age = 0;
        panel->timer = 0;
    case 1:
        if (panel->timer == 0) {
            BtlCmdListBuild();
        } else {
            BtlCmdListTextRender();
            panel->state = 0x10;
        }
        panel->timer++;
        break;
    case 16:
        left->width = 36.0f;
        right->x = 128.0f;
        panel->state++;
        panel->timer = 0;
    case 17:
        if (++panel->timer >= 0x10) {
            left->x = 144.0f;
            right->width = 328.0f;
            right->scale = 1.0f;
            left->scale = 1.0f;
            panel->state++;
            panel->slide = 0.0f;
        } else {
            left->x = 144.0f - (1.0f - SLOT(f32 (*)(s32), 0x100A44)(panel->timer << 10)) * 64.0f;
            right->width = (1.0f - SLOT(f32 (*)(s32), 0x100A44)(panel->timer << 10)) * 64.0f + 328.0f;
            left->scale = right->scale = panel->timer * 0.0625f;
            panel->slide = (16.0f - panel->timer) * 8.0f;
        }
        break;
    case 32:
        panel->timer = 0;
        panel->state++;
    case 33:
        if (++panel->timer >= 4) {
            panel->state = 0xFF;
        }
        break;
    case 48:
        panel->timer = 0;
        panel->state++;
    case 49:
        if (++panel->timer >= 4) {
            panel->state = 0;
        }
        break;
    }
    if (panel->fade < 1.0f) {
        panel->fade += 0.0625f;
        if (panel->fade > 1.0f) {
            panel->fade = 1.0f;
        }
    } else {
        panel->age++;
    }
}
