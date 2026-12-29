#include "common.h"
#include "field_draw.h"

extern s32 FieldCompassDraw();
extern s32 FieldCamGetZoomMode();
extern u16 gMsgState;
extern s16 gMsgAutoCloseTimer;

/* the entries found on this map, at most eight */
typedef struct {
    s32 count;
    u8 list[8];
} Found1B73A8;

extern Found1B73A8 D_002373F8;
extern u8 gFieldMenuOpen;
extern u8 gFieldShopOpen;
extern s32 D_002397F0;
extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXLIST D_002397C8;
extern NJS_SPRITE *D_00239DB4;
extern s32 D_002373F0;
extern void FieldPolarOffset(NJS_POINT3 *out, f32 x, f32 y, f32 angle);

void MsgAutoCloseHold(void) {
    s32 temp_v0;

    if (D_002397F0 != 0) {
        temp_v0 = FieldCompassDraw();
        if (temp_v0 == 1) {
            if (gFieldMenuOpen == 0) {
                if (gFieldShopOpen == 0) {
                    if ((FieldCamGetZoomMode() != temp_v0) && (D_002373F8.count != 0) && (gMsgState != 0xFFFF) && ((gMsgState & 0xF000) != 0xE000)) {
                        goto block_8;
                    }
                }
            } else {
block_8:
                gMsgAutoCloseTimer = 0;
            }
        }
    }
}

/* the sixteen sprites of the radial menu: eight of them on a circle */
void func_001B7278(void) {
    NJS_POINT3 offset;
    s32 i;
    f32 angle;

    angle = 22.5f;
    for (i = 0; i < 16; i++) {
        D_00239DB4[i].tlist = &gMsgTexList;
        D_00239DB4[i].sx = 1.0f;
        D_00239DB4[i].sy = 1.0f;
        D_00239DB4[i].ang = 0;
        D_00239DB4[i].p.x = 560.0f;
        D_00239DB4[i].p.y = 80.0f;
        D_00239DB4[i].p.z = 0.0f;
    }
    D_00239DB4[1].tlist = &D_002397C8;
    D_00239DB4[1].p.x = 128.0f;
    D_00239DB4[1].p.y = 48.0f;
    for (i = 0; i < 8; i++, angle += 45.0f) {
        FieldPolarOffset(&offset, 47.0f, 96.0f, angle);
        D_00239DB4[4 + i].p.x += offset.x;
        D_00239DB4[4 + i].p.y += offset.z;
    }
    D_002373F0 = 0;
}

typedef struct {
    u16 unk0;
    u16 unk2;
    u8 unk4[0x14];
} Unk1B73A8;

extern Unk1B73A8 *D_0023A394;
extern s32 D_0023A39C;
extern u8 *gSaveData;
extern void EvtScnrFlagSet(u16 flag, s32 value);

void func_001B73A8(void) {
    Unk1B73A8 *entry = D_0023A394;
    s32 i;

    EvtScnrFlagSet(0x8F7, 0);
    gSaveData[0x669] = 0;
    D_002373F8.count = 0;
    for (i = 0; i < 8; i++) {
        EvtScnrFlagSet(0x860 + i, 0);
        D_002373F8.list[i] = 0;
    }
    for (i = 0; i < D_0023A39C; i++) {
        if (entry->unk2 == 0) {
            do {
            } while (0);
            entry++;
            continue;
        }
        if (gSaveData[0x668] == entry->unk0) {
            D_002373F8.list[D_002373F8.count] = i;
            D_002373F8.count++;
        }
        entry++;
        if (D_002373F8.count >= 8) {
            break;
        }
    }
}
