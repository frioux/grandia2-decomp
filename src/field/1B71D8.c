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

extern Found1B73A8 gFieldCompassPlaces;
extern u8 gFieldMenuOpen;
extern u8 gFieldShopOpen;
extern s32 gFieldCompassMode;
extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXLIST gTextTexList;
extern NJS_SPRITE *gFieldCompassSprites;
extern s32 gFieldCompassDistance;
extern void FieldPolarOffset(NJS_POINT3 *out, f32 x, f32 y, f32 angle);

void MsgAutoCloseHold(void) {
    s32 temp_v0;

    if (gFieldCompassMode != 0) {
        temp_v0 = FieldCompassDraw();
        if (temp_v0 == 1) {
            if (gFieldMenuOpen == 0) {
                if (gFieldShopOpen == 0) {
                    if ((FieldCamGetZoomMode() != temp_v0) && (gFieldCompassPlaces.count != 0) && (gMsgState != 0xFFFF) && ((gMsgState & 0xF000) != 0xE000)) {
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
void FieldCompassSpritesInit(void) {
    NJS_POINT3 offset;
    s32 i;
    f32 angle;

    angle = 22.5f;
    for (i = 0; i < 16; i++) {
        gFieldCompassSprites[i].tlist = &gMsgTexList;
        gFieldCompassSprites[i].sx = 1.0f;
        gFieldCompassSprites[i].sy = 1.0f;
        gFieldCompassSprites[i].ang = 0;
        gFieldCompassSprites[i].p.x = 560.0f;
        gFieldCompassSprites[i].p.y = 80.0f;
        gFieldCompassSprites[i].p.z = 0.0f;
    }
    gFieldCompassSprites[1].tlist = &gTextTexList;
    gFieldCompassSprites[1].p.x = 128.0f;
    gFieldCompassSprites[1].p.y = 48.0f;
    for (i = 0; i < 8; i++, angle += 45.0f) {
        FieldPolarOffset(&offset, 47.0f, 96.0f, angle);
        gFieldCompassSprites[4 + i].p.x += offset.x;
        gFieldCompassSprites[4 + i].p.y += offset.z;
    }
    gFieldCompassDistance = 0;
}

typedef struct {
    u16 unk0;
    u16 unk2;
    u8 unk4[0x14];
} Unk1B73A8;

extern Unk1B73A8 *gFieldMapCompassPlaces;
extern s32 gFieldMapCompassPlaceCount;
extern u8 *gSaveData;
extern void EvtScnrFlagSet(u16 flag, s32 value);

void FieldCompassCollectPlaces(void) {
    Unk1B73A8 *entry = gFieldMapCompassPlaces;
    s32 i;

    EvtScnrFlagSet(0x8F7, 0);
    gSaveData[0x669] = 0;
    gFieldCompassPlaces.count = 0;
    for (i = 0; i < 8; i++) {
        EvtScnrFlagSet(0x860 + i, 0);
        gFieldCompassPlaces.list[i] = 0;
    }
    for (i = 0; i < gFieldMapCompassPlaceCount; i++) {
        if (entry->unk2 == 0) {
            do {
            } while (0);
            entry++;
            continue;
        }
        if (gSaveData[0x668] == entry->unk0) {
            gFieldCompassPlaces.list[gFieldCompassPlaces.count] = i;
            gFieldCompassPlaces.count++;
        }
        entry++;
        if (gFieldCompassPlaces.count >= 8) {
            break;
        }
    }
}
