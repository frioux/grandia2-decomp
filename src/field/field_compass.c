/* The compass, which points at the chosen one of the map's places, and number digits. */
#include "common.h"
#include "field_draw.h"
#include "field_save.h"
#include "field_camera.h"
#include "field_pad.h"
#include "field_party.h"
#include "slots.h"

typedef struct {
    NJS_TEXANIM anim[9];
} Anims;

typedef struct {
    u8 unk0[0xC];
    f32 angle;
} Camera;

/* a place of the map the compass can point at */
typedef struct {
    u16 area;
    u16 enabled;
    u16 name;
    u8 unk6[0x6];
    f32 x;
    f32 y;
    f32 z;
} CompassPlace;

/* the places found on this map, at most eight */
typedef struct {
    s32 count;
    s8 index[8];
} CompassPlaceList;

extern s32 fldUIntDigitCount;
extern s32 fldIntDigitCount;
extern s32 fldIntDigitCountN;
extern s32 FieldCamGetZoomMode();
extern u16 gMsgState;
extern s16 gMsgAutoCloseTimer;
extern CompassPlaceList gFieldCompassPlaces;
extern u8 gFieldMenuOpen;
extern u8 gFieldShopOpen;
extern s32 gFieldCompassMode;
extern NJS_TEXLIST gMsgTexList;
extern NJS_TEXLIST gTextTexList;
extern NJS_SPRITE *gFieldCompassSprites;
extern f32 gFieldCompassDistance;
extern void FieldPolarOffset(NJS_POINT3 *out, f32 x, f32 y, f32 angle);
extern s32 gFieldMapCompassPlaceCount;
extern void EvtScnrFlagSet(u16 flag, s32 value);
extern CompassPlace *gFieldMapCompassPlaces;
extern Anims gFieldCompassAnimsInit;
extern u8 *gCompassTextBuffer;
extern s32 gFieldPlayFrames;
extern f32 gFieldCompassIdleSwing;
extern f32 gFieldCompassPlaceDistance;
extern s32 EvtScnrFlagGet(s32 flag);
extern s32 FieldGetState(void);
extern Camera *FldCamConfigGet(void);
extern s32 FogIsOn(void);
extern f32 *PartyLeaderGetPosition(void);
extern void FadeGet(f32 *color, f32 *rate);
extern void MsgClose(void);
extern s32 MsgTextCopy(u16 id, u8 *out, s32 boxed);
extern void MsgBuildFromString(u8 *text, s32 length);

s32 FieldCompassDraw(void);
extern void ScriptVarWrite(u8 width, u16 offset, u32 value);

/* the digits of value, most significant first; divisor is the highest place */
s32 FldUIntToDigits(u32 value, u8 *out, u32 divisor) {
    s32 started = 0;
    u32 digit;

    divisor *= 10;
    fldUIntDigitCount = 0;
    while (divisor != 0) {
        digit = value / divisor;
        if (digit != 0 || started) {
            started = 1;
            out[fldUIntDigitCount++] = digit;
        }
        value -= digit * divisor;
        divisor /= 10;
    }
    if (fldUIntDigitCount == 0) {
        out[0] = 0;
        fldUIntDigitCount = 1;
    }
    out[fldUIntDigitCount] = 0;
    return fldUIntDigitCount;
}

/* the same for a signed value of up to eight digits */
s32 FldIntToDigits(s32 value, u8 *out) {
    s32 started = 0;
    s32 divisor = 10000000;
    s32 digit;

    fldIntDigitCount = 0;
    while (divisor != 0) {
        digit = value / divisor;
        if (digit != 0 || started) {
            started = 1;
            out[fldIntDigitCount++] = digit < 0 ? -digit : digit;
        }
        value -= digit * divisor;
        divisor /= 10;
    }
    if (fldIntDigitCount == 0) {
        out[0] = 0;
        fldIntDigitCount = 1;
    }
    out[fldIntDigitCount] = 0;
    return fldIntDigitCount;
}

/* the same for the lowest length digits */
s32 FldIntToDigitsN(s32 value, u8 *out, s32 length) {
    s32 quotient;
    s32 i;

    fldIntDigitCountN = 0;
    while (length != 0) {
        length--;
        quotient = value;
        for (i = 0; i < length; i++) {
            quotient /= 10;
        }
        if (quotient != 0) {
            out[fldIntDigitCountN++] = __builtin_abs(quotient % 10);
        }
    }
    if (fldIntDigitCountN == 0) {
        out[0] = 0;
        fldIntDigitCountN = 1;
    }
    out[fldIntDigitCountN] = 0;
    return fldIntDigitCountN;
}

/* draws the compass and, while it shows, keeps a message from closing itself */
void MsgAutoCloseHold(void) {
    if (gFieldCompassMode != 0 && FieldCompassDraw() == 1) {
        if (gFieldMenuOpen != 0 || (gFieldShopOpen == 0 && FieldCamGetZoomMode() != 1 && gFieldCompassPlaces.count != 0 && gMsgState != 0xFFFF && (gMsgState & 0xF000) != 0xE000)) {
            gMsgAutoCloseTimer = 0;
        }
    }
}

/* the compass's sixteen sprites, eight of them in a circle */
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

/* lists the enabled places of the save's compass area */
void FieldCompassCollectPlaces(void) {
    CompassPlace *entry = gFieldMapCompassPlaces;
    s32 i;

    EvtScnrFlagSet(0x8F7, 0);
    gSaveData->radarGroup = 0;
    gFieldCompassPlaces.count = 0;
    for (i = 0; i < 8; i++) {
        EvtScnrFlagSet(0x860 + i, 0);
        gFieldCompassPlaces.index[i] = 0;
    }
    for (i = 0; i < gFieldMapCompassPlaceCount; i++) {
        if (entry->enabled == 0) {
            entry++;
            continue;
        }
        if (gSaveData->compassZone == entry->area) {
            gFieldCompassPlaces.index[gFieldCompassPlaces.count] = i;
            gFieldCompassPlaces.count++;
        }
        entry++;
        if (gFieldCompassPlaces.count >= 8) {
            break;
        }
    }
}

/* points the compass at a place, counted from 1 */
void FieldCompassSetPlace(s32 place) {
    gSaveData->radarGroup = place - 1;
}

/* the compass: its needle, the marks of the places and the chosen one's name;
 * -1 when hidden, 1 with no place to point at */
s32 FieldCompassDraw(void) {
    NJS_POINT3 way;
    CompassPlace *place = gFieldMapCompassPlaces;
    Anims anims = gFieldCompassAnimsInit;
    f32 fadeColor;
    f32 fadeRate;
    f32 *at;
    f32 x;
    f32 z;
    f32 len;
    f32 dx;
    f32 dz;
    s32 turn;
    s32 i;
    FieldActor *actor;
    if ((EvtScnrFlagGet(0x8C5) || (FieldGetState() != 2)) || gFieldMenuOpen) {
        gMsgAutoCloseTimer = 0;
        return -1;
    }
    if ((((gFieldShopOpen || (FieldCamGetZoomMode() == 1)) || EvtScnrFlagGet(0x8F3)) || EvtScnrFlagGet(0x8F0)) || EvtScnrFlagGet(0x8F7)) {
        return -1;
    }
    if ((gMsgState != 0xFFFF) && ((gMsgState & 0xF000) != 0xE000)) {
        gMsgAutoCloseTimer = 0;
        return -1;
    }
    njTextureFilterMode(0);
    njColorBlendingMode(0, 8);
    njColorBlendingMode(1, 6);
    njControl3D(0);
    if (FogIsOn()) {
        njFogDisable();
    }
    for (i = 0; i < 16; i++) {
        gFieldCompassSprites[i].tanim = anims.anim;
    }
    gFieldCompassSprites[12].ang = camField.yaw - ((s32) ((FldCamConfigGet()->angle * 65536.0) / 360.0));
    /* read as an int so that the angle is stored before it */
    ((void (*)(NJS_SPRITE *, s32, f32, u32))*(s32 *)njDrawSprite2DSlot)(&gFieldCompassSprites[12], 7, -16.1f, 0x21);
    njDrawSprite2D(&gFieldCompassSprites[13], 8, -16.2f, 0x21);
    if (gFieldCompassPlaces.count == 0) {
        if (FogIsOn()) {
            njFogEnable();
        }
        return 1;
    }
    place += gFieldCompassPlaces.index[gSaveData->radarGroup];
    at = PartyLeaderGetPosition();
    x = at[0];
    z = -at[2];
    gFieldCompassSprites[0].ang = camField.yaw;
    FadeGet(&fadeColor, &fadeRate);
    if (((gFieldPad->pressed & (PAD_Y | PAD_START)) == PAD_Y) && (fadeRate == 0.0f)) {
        if ((gMsgState & 0xF000) == 0xE000) {
            MsgClose();
        }
        i = 0;
        if (gMsgState == 0xEF00) {
            do {
                gSaveData->radarGroup++;
                if (gSaveData->radarGroup >= gFieldCompassPlaces.count) {
                    gSaveData->radarGroup = 0;
                }
                if (!EvtScnrFlagGet((u16) (gSaveData->radarGroup + 0x860))) {
                    break;
                }
            } while (++i < gFieldCompassPlaces.count);
        }
        place = gFieldMapCompassPlaces;
        place += gFieldCompassPlaces.index[gSaveData->radarGroup];
        gFieldCompassDistance = 99999.0f;
    }
    way.x = place->x - x;
    way.y = 0;
    way.z = (-place->z) - z;
    len = njSqrt(njInnerProduct(&way, &way));
    if (0.0f < len) {
        turn = (s32) ((asinf(way.x / len) * 65536.0) / 6.283184);
        if (way.z < 0.0f) {
            turn = 0x8000 - turn;
        }
    }
    actor = PartyMemberGet(0);
    if (((((actor->vector[0] == 0.0f) && (actor->vector[1] == 0.0f)) && (actor->vector[2] == 0.0f)) && (gFieldPad->triggerL == 0.0f)) && (gFieldPad->triggerR == 0.0f)) {
        gFieldCompassIdleSwing = sinf((f32) gFieldPlayFrames);
        gFieldCompassSprites[0].ang += turn + ((s32) ((gFieldCompassIdleSwing * 65536.0) / 360.0));
    } else {
        gFieldCompassSprites[0].ang += turn;
    }
    {
        f32 placeZ = -place->z;
        dx = x - place->x;
        dz = z - placeZ;
    }
    gFieldCompassPlaceDistance = njSqrt((dx * dx) + (dz * dz));
    if (gFieldCompassDistance == 99999.0f) {
        s32 length;
        memset(gCompassTextBuffer, 0, 0x400);
        length = MsgTextCopy(place->name - 0x3000, gCompassTextBuffer, 0);
        if (length != 0) {
            MsgBuildFromString(gCompassTextBuffer, length);
            gMsgAutoCloseTimer = 60;
        }
    }
    if (FieldCamGetZoomMode() >= 2) {
        if (gFieldCompassPlaceDistance <= 1000.0f) {
            gFieldCompassSprites[2].sx = gFieldCompassSprites[2].sy = 0.0f;
        } else if (gFieldCompassPlaceDistance <= 12000.0f) {
            gFieldCompassSprites[2].sx = gFieldCompassSprites[2].sy = (gFieldCompassPlaceDistance - 1000.0f) / 11000.0f * 0.7f + 0.3;
        } else {
            gFieldCompassSprites[2].sx = gFieldCompassSprites[2].sy = 1.0f;
        }
    } else {
        if (gFieldCompassPlaceDistance <= 7500.0f) {
            if (gFieldCompassPlaceDistance <= 1600.0f) {
                gFieldCompassSprites[2].sx = gFieldCompassSprites[2].sy = gFieldCompassPlaceDistance / 1600.0f * 0.8f;
            } else {
                gFieldCompassSprites[2].sx = gFieldCompassSprites[2].sy = (gFieldCompassPlaceDistance - 1600.0f) / 5900.0f * 0.2f + 0.8f;
            }
        } else {
            gFieldCompassSprites[2].sx = gFieldCompassSprites[2].sy = 1.0f;
        }
    }
    gFieldCompassDistance = gFieldCompassPlaceDistance;
    njDrawSprite2D(&gFieldCompassSprites[0], 1, -16.0f, 0x21);
    njDrawSprite2D(&gFieldCompassSprites[2], 0, -16.2f, 0x21);
    for (i = 0; i < 8; i++) {
        if (i >= gFieldCompassPlaces.count) {
            njDrawSprite2D(&gFieldCompassSprites[i + 4], 6, -16.0f, 0x21);
        } else
            if (EvtScnrFlagGet((u16) (i + 0x860))) {
            njDrawSprite2D(&gFieldCompassSprites[i + 4], 6, -16.0f, 0x21);
        } else
            if (i == gSaveData->radarGroup) {
            njDrawSprite2D(&gFieldCompassSprites[i + 4], 5, -16.0f, 0x21);
        } else {
            njDrawSprite2D(&gFieldCompassSprites[i + 4], 2, -16.0f, 0x21);
        }
    }
    if (FogIsOn()) {
        njFogEnable();
    }
    return 0;
}

/* tells the scripts which compass area the party is in, counted from 1 */
void FieldPlaceToScriptVar(void) {
    ScriptVarWrite(2, 0x120, gSaveData->compassZone + 1);
}
