/* The debug menu's SWITCH pages: the switches in btlFlags, the tests, the grid
 * over the screen and the textures in memory; and the empty pages of the ETC
 * menu (dbg_units.c). */
#include "common.h"
#include "slots.h"
#include "btl_dbg.h"
#include "btl_draw.h"
#include "btl_unit.h"
#include "btl_unit.h"

void DebugItemDataPage(void) {
}

void DebugMagicDataPage(void) {
}

/* The debug menu's page of switches. */
void DbgBtlSwitchMenu(void) {
    switch (btlFlags & 0xFFF0) {
    case DBG_DISPLAY:
        DebugDisplayPage();
        return;
    case DBG_TEXTURE:
        BtlDebugTexturePage();
        return;
    case DBG_TEST:
        DbgBtlTestMenu();
        return;
    }
    DBG_MOVE_CURSOR(9) else if (btlPads[1].pressed & (PAD_LEFT | PAD_RIGHT)) {
        switch (btlDebugCursor) {
        case 0:
            btlFlags ^= BTL_WAIT_VBLANK;
            break;
        case 1:
            btlFlags ^= BTL_EVERY_VBLANK;
            break;
        case 2:
            if (btlStartMode == 0) {
                btlFlags ^= 0x20000;
            }
            break;
        case 3:
            btlFlags ^= BTL_FIXED_DAMAGE;
            break;
        case 4:
            btlFlags ^= BTL_NO_DEATH;
            break;
        case 5:
            btlFlags ^= BTL_FREE_MOVES;
            break;
        }
    }
    if (btlPads[1].pressed & PAD_A) {
        switch (btlDebugCursor) {
        case 0:
            btlFlags ^= BTL_WAIT_VBLANK;
            break;
        case 1:
            btlFlags ^= BTL_EVERY_VBLANK;
            break;
        case 2:
            if (btlStartMode == 0) {
                btlFlags ^= 0x20000;
            }
            break;
        case 3:
            btlFlags ^= BTL_FIXED_DAMAGE;
            break;
        case 4:
            btlFlags ^= BTL_NO_DEATH;
            break;
        case 5:
            btlFlags ^= BTL_FREE_MOVES;
            break;
        case 6:
            DBG_OPEN_PAGE(DBG_DISPLAY);
            break;
        case 7:
            DBG_OPEN_PAGE(DBG_TEXTURE);
            break;
        case 8:
            DBG_OPEN_PAGE(DBG_TEST);
            break;
        }
    }
    njPrint(AT(1, 7), STR_00167250);
    DbgBtlPrintCursor(1, btlDebugCursor + 9);
    if (btlFlags & BTL_WAIT_VBLANK) {
        njPrint(AT(3, 9), STR_00167260);
    } else {
        njPrint(AT(3, 9), STR_00167270);
    }
    njPrint(AT(3, 10), STR_00167280);
    DbgBtlPrintOnOff(12, 10, btlFlags & BTL_EVERY_VBLANK);
    njPrint(AT(3, 11), STR_00167290);
    DbgBtlPrintOnOff(11, 11, btlFlags & 0x20000);
    njPrint(AT(3, 12), STR_00167298);
    DbgBtlPrintOnOff(17, 12, (btlFlags >> 20 ^ 1) & 1);
    njPrint(AT(3, 13), STR_001672A8);
    DbgBtlPrintOnOff(12, 13, btlFlags & BTL_NO_DEATH);
    njPrint(AT(3, 14), STR_001672B8);
    DbgBtlPrintOnOff(12, 14, btlFlags & BTL_FREE_MOVES);
    njPrint(AT(3, 15), STR_001672C8);
    njPrint(AT(3, 16), STR_001672E0);
    njPrint(AT(3, 17), STR_001672F0);
}

void DbgBtlTestMenu(void) {
    switch (btlFlags & 0xFFFF) {
    case DBG_SCREEN_FX:
        DbgBtlScreenFxPage();
        return;
    case DBG_MOVIE:
        DbgBtlMoviePage();
        return;
    case DBG_SOUND:
        SoundTest();
        return;
    case DBG_GRID:
        DbgBtlDrawGrid();
        return;
    }
    DBG_MOVE_CURSOR(4)
    if (btlPads[1].pressed & PAD_A) {
        switch (btlDebugCursor) {
        case 0:
            DBG_OPEN_PAGE(DBG_SCREEN_FX);
            break;
        case 1:
            DBG_OPEN_PAGE(DBG_MOVIE);
            break;
        case 2:
            DBG_OPEN_PAGE(DBG_SOUND);
            break;
        case 3:
            btlFlags |= DBG_GRID;
            break;
        }
    }
    njPrint(AT(1, 7), STR_00167348);
    DbgBtlPrintCursor(1, btlDebugCursor + 9);
    njPrint(AT(3, 9), STR_00167358);
    njPrint(AT(3, 10), STR_00167368);
    njPrint(AT(3, 11), STR_00167378);
    njPrint(AT(3, 12), STR_00167388);
}

/* Draws lines every 32 pixels, brighter every 160. */
void DbgBtlDrawGrid(void) {
    BtlColorVertex v[4];
    s32 i;
    f32 x;
    v[0].z = (v[1].z = (v[2].z = (v[3].z = 1.0f)));
    v[0].color = (v[1].color = (v[2].color = (v[3].color = 0xFF006000)));
    v[0].y = (v[1].y = 0.0f);
    v[2].y = (v[3].y = 480.0f);
    for (i = 1; i < 0x14; i++) {
        x = (i * 32.0f) - 1.0f;
        v[0].x = x;
        v[2].x = x;
        if (!(i & 1)) {
            x += 2.0f;
        } else {
            x += 1.0f;
        }
        v[1].x = (v[3].x = x);
        if (((i == 5) || (i == 10)) || (i == 15)) {
            v[0].color = (v[1].color = (v[2].color = (v[3].color = 0xFFC0C0C0)));
            v[1].x = (v[3].x = v[0].x + 2.0f);
            njDrawPolygon(v, 4, 0);
            v[0].color = (v[1].color = (v[2].color = (v[3].color = 0xFF006000)));
        } else {
            njDrawPolygon(v, 4, 0);
        }
    }
    v[0].x = (v[1].x = 0.0f);
    v[2].x = (v[3].x = 640.0f);
    for (i = 1; i < 0xF; i++) {
        x = (i * 32.0f) - 1.0f;
        v[0].y = x;
        v[2].y = x;
        if (i & 1) {
            x += 2.0f;
        } else {
            x += 1.0f;
        }
        v[1].y = (v[3].y = x);
        if ((i == 5) || (i == 10)) {
            v[0].color = (v[1].color = (v[2].color = (v[3].color = 0xFFC0C0C0)));
            v[1].y = (v[3].y = v[0].y + 2.0f);
            njDrawPolygon(v, 4, 0);
            /* matching quirk: the colour passes through `x`, which nothing reads */
            x = (v[1].color = (v[2].color = (v[3].color = 0xFF006000)));
            v[0].color = x;
        } else {
            njDrawPolygon(v, 4, 0);
        }
    }
}

/* Shows a texture that is loaded: to the width of 256, or as it is. */
void BtlDebugTexturePage(void) {
    BtlTexVertex corner[4];
    LoadedTexture *texture;
    TextureImage *image;
    if (btlPads[1].pressed & (PAD_UP | PAD_DOWN)) {
        btlDebugCursor ^= 1;
    }

    if (btlPads[1].pressed & PAD_LEFT) {
        if (btlPads[1].held & PAD_A) {
            btlDebugUnit -= 10;
        } else {
            btlDebugUnit -= 1;
        }
        if (btlDebugUnit < 0) {
            btlDebugUnit = LOADED_TEXTURE_COUNT - 1;
        }
    } else if (btlPads[1].pressed & PAD_RIGHT) {
        if (btlPads[1].held & PAD_A) {
            btlDebugUnit += 10;
        } else {
            btlDebugUnit += 1;
        }
        if (btlDebugUnit >= LOADED_TEXTURE_COUNT) {
            btlDebugUnit = 0;
        }
    }
    texture = LOADED_TEXTURES;
    texture += btlDebugUnit;
    njPrint(AT(1, 7), STR_00167398);
    image = &texture->image;
    njPrint(AT(3, 9), STR_001673A0, btlDebugUnit, LOADED_TEXTURE_COUNT);
    njPrint(AT(3, 10), STR_001673B0, texture->id);
    njPrint(AT(3, 11), STR_001673C0, texture->unk4);
    njPrint(AT(3, 12), STR_001673D0, texture->unk10);
    njPrint(AT(3, 13), STR_001673E0, image->width);
    njPrint(AT(3, 14), STR_001673F0, image->height);
    njPrint(AT(3, 15), STR_00167400, texture->users);
    if (texture->users == 0) {
        return;
    }
    corner[0].color = corner[1].color = corner[2].color = corner[3].color = 0xFFFFFFFF;
    corner[0].z = corner[1].z = corner[2].z = corner[3].z = 1.1f;
    corner[0].u = 0.0f;
    corner[0].v = 0.0f;
    corner[1].u = 0.0f;
    corner[1].v = 1.0f;
    corner[2].u = 1.0f;
    corner[2].v = 0.0f;
    corner[3].u = 1.0f;
    corner[3].v = 1.0f;
    if (btlDebugCursor == 0) {
        corner[0].y = 192.0f;
        corner[1].x = corner[0].x = 352.0f;
        corner[1].y = image->height * (256.0f / image->width) + 192.0f;
        corner[2].x = 608.0f;
        corner[2].y = 192.0f;
        corner[3].x = 608.0f;
        corner[3].y = image->height * (256.0f / image->width) + 192.0f;
    } else {
        corner[0].x = 608.0f - image->width;
        corner[0].y = 448.0f - image->height;
        corner[1].x = 608.0f - image->width;
        corner[1].y = 448.0f;
        corner[2].x = 608.0f;
        corner[2].y = 448.0f - image->height;
        corner[3].x = 608.0f;
        corner[3].y = 448.0f;
    }
    njDrawTexture(corner, 4, texture->id, 1);
}
