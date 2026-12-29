/* The compass, which points at the chosen one of the map's places. */
#include "common.h"
#include "field_draw.h"

typedef struct {
    NJS_TEXANIM anim[9];
} Anims;

typedef struct {
    u16 id;
    u8 pad2[2];
    u16 name;
    u8 pad6[6];
    f32 x;
    f32 y;
    f32 z;
} Place;

typedef struct {
    s32 count;
    s8 index[8];
} PlaceList;

typedef struct {
    u8 pad0[0x669];
    s8 place;
} Party;

typedef struct {
    u8 pad0[0x58];
    s32 heading;
} View;

typedef struct {
    u8 pad0[0x10];
    s32 held;
    u8 pad14[4];
    u16 stickX;
    u16 stickY;
} Pad;

typedef struct {
    u8 pad0[0x14];
    f32 velX;
    f32 velY;
    f32 velZ;
} Actor;

typedef struct {
    u8 pad0[0xC];
    f32 angle;
} Camera;

extern Anims gFieldCompassAnimsInit;
extern Place *gFieldMapCompassPlaces;
extern Party *gSaveData;
extern PlaceList gFieldCompassPlaces;
extern NJS_SPRITE *gFieldCompassSprites;
extern View camField;
extern Pad *gFieldPad;
extern u8 gFieldMenuOpen;
extern u8 gFieldShopOpen;
extern u16 gMsgState;
extern s16 gMsgAutoCloseTimer;
extern u8 *gCompassTextBuffer;
extern s32 gFieldPlayFrames;
extern f32 gFieldCompassIdleSwing;
extern f32 gFieldCompassPlaceDistance;
extern f32 gFieldCompassDistance;
extern s32 EvtScnrFlagGet(s32 flag);
extern s32 FieldGetState(void);
extern s32 FieldCamGetZoomMode(void);
extern Camera *FldCamConfigGet(void);
extern s32 FogIsOn(void);
extern f32 *PartyLeaderGetPosition(void);
extern void FadeGet(f32 *x, f32 *y);
extern void MsgClose(void);
extern s32 MsgTextCopy(u16 id, u8 *out, s32 boxed);
extern void MsgBuildFromString(u8 *text, s32 length);
extern Actor *PartyMemberGet(s32 index);

s32 FieldCompassDraw(void) {
    NJS_POINT3 way;
    Place *place = gFieldMapCompassPlaces;
    Anims anims = gFieldCompassAnimsInit;
    f32 stickX;
    f32 stickY;
    f32 *at;
    f32 x;
    f32 z;
    f32 len;
    f32 dx;
    f32 dz;
    s32 turn;
    s32 i;
    Actor *actor;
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
    ((void (*)(s32)) (*((s32 *) 0x100A68)))(0);
    ((void (*)(s32, s32)) (*((s32 *) 0x100588)))(0, 8);
    ((void (*)(s32, s32)) (*((s32 *) 0x100588)))(1, 6);
    ((void (*)(s32)) (*((s32 *) 0x100594)))(0);
    if (FogIsOn()) {
        ((void (*)(void)) (*((s32 *) 0x10066C)))();
    }
    for (i = 0; i < 16; i++) {
        gFieldCompassSprites[i].tanim = anims.anim;
    }
    gFieldCompassSprites[12].ang = camField.heading - ((s32) ((FldCamConfigGet()->angle * 65536.0) / 360.0));
    ((void (*)(NJS_SPRITE *, s32, f32, u32)) (*((s32 *) 0x100614)))(&gFieldCompassSprites[12], 7, -16.1f, 0x21);
    ((void (*)(NJS_SPRITE *, s32, f32, u32)) (*((s32 *) 0x100614)))(&gFieldCompassSprites[13], 8, -16.2f, 0x21);
    if (gFieldCompassPlaces.count == 0) {
        if (FogIsOn()) {
            ((void (*)(void)) (*((s32 *) 0x100670)))();
        }
        return 1;
    }
    place += gFieldCompassPlaces.index[gSaveData->place];
    at = PartyLeaderGetPosition();
    x = at[0];
    z = -at[2];
    gFieldCompassSprites[0].ang = camField.heading;
    FadeGet(&stickX, &stickY);
    if (((gFieldPad->held & 0x208) == 0x200) && (stickY == 0.0f)) {
        if ((gMsgState & 0xF000) == 0xE000) {
            MsgClose();
        }
        i = 0;
        if (gMsgState == 0xEF00) {
            do {
                /* matching quirk: two equal arms, merged by the compiler */
                if (gSaveData != 0) {
                    gSaveData->place++;
                } else {
                    gSaveData->place++;
                }
                if (gSaveData->place >= gFieldCompassPlaces.count) {
                    gSaveData->place = 0;
                }
                if (!EvtScnrFlagGet((u16) (gSaveData->place + 0x860))) {
                    break;
                }
            } while (++i < gFieldCompassPlaces.count);
        }
        place = gFieldMapCompassPlaces;
        place += gFieldCompassPlaces.index[gSaveData->place];
        gFieldCompassDistance = 99999.0f;
    }
    way.x = place->x - x;
    way.y = 0;
    way.z = (-place->z) - z;
    len = ((f32 (*)(f32)) (*((s32 *) 0x100A4C)))(((f32 (*)(NJS_POINT3 *, NJS_POINT3 *)) (*((s32 *) 0x100730)))(&way, &way));
    if (0.0f < len) {
        turn = (s32) ((((f32 (*)(f32)) (*((s32 *) 0x101908)))(way.x / len) * 65536.0) / 6.283184);
        if (way.z < 0.0f) {
            turn = 0x8000 - turn;
        }
    }
    actor = PartyMemberGet(0);
    if (((((actor->velX == 0.0f) && (actor->velY == 0.0f)) && (actor->velZ == 0.0f)) && (gFieldPad->stickY == 0.0f)) && (gFieldPad->stickX == 0.0f)) {
        gFieldCompassIdleSwing = ((f32 (*)(f32)) (*((s32 *) 0x101978)))((f32) gFieldPlayFrames);
        gFieldCompassSprites[0].ang += turn + ((s32) ((gFieldCompassIdleSwing * 65536.0) / 360.0));
    } else {
        gFieldCompassSprites[0].ang += turn;
    }
    {
        f32 placeZ = -place->z;
        dx = x - place->x;
        dz = z - placeZ;
    }
    gFieldCompassPlaceDistance = ((f32 (*)(f32)) (*((s32 *) 0x100A4C)))((dx * dx) + (dz * dz));
    if (gFieldCompassDistance == 99999.0f) {
        s32 length;
        ((void (*)(u8 *, s32, s32)) (*((s32 *) 0x10199C)))(gCompassTextBuffer, 0, 0x400);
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
    ((void (*)(NJS_SPRITE *, s32, f32, u32)) (*((s32 *) 0x100614)))(&gFieldCompassSprites[0], 1, -16.0f, 0x21);
    ((void (*)(NJS_SPRITE *, s32, f32, u32)) (*((s32 *) 0x100614)))(&gFieldCompassSprites[2], 0, -16.2f, 0x21);
    for (i = 0; i < 8; i++) {
        if (i >= gFieldCompassPlaces.count) {
            ((void (*)(NJS_SPRITE *, s32, f32, u32)) (*((s32 *) 0x100614)))(&gFieldCompassSprites[i + 4], 6, -16.0f, 0x21);
        } else
            if (EvtScnrFlagGet((u16) (i + 0x860))) {
            ((void (*)(NJS_SPRITE *, s32, f32, u32)) (*((s32 *) 0x100614)))(&gFieldCompassSprites[i + 4], 6, -16.0f, 0x21);
        } else
            if (i == gSaveData->place) {
            ((void (*)(NJS_SPRITE *, s32, f32, u32)) (*((s32 *) 0x100614)))(&gFieldCompassSprites[i + 4], 5, -16.0f, 0x21);
        } else {
            ((void (*)(NJS_SPRITE *, s32, f32, u32)) (*((s32 *) 0x100614)))(&gFieldCompassSprites[i + 4], 2, -16.0f, 0x21);
        }
    }
    if (FogIsOn()) {
        ((void (*)(void)) (*((s32 *) 0x100670)))();
    }
    return 0;
}
