#include "common.h"
#include "slots.h"
#include "btl_dbg.h"
#include "btl_unit.h"

#define PRINT ((s32 (*)(s32, const char *, ...))*(s32 *)njPrintSlot)
#define VPRINT njPrint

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
                btlFlags ^= 0x200000;
                break;
            case 1:
                btlFlags ^= 0x40000;
                break;
            case 2:
                if (btlStartMode == 0) {
                    btlFlags ^= 0x20000;
                }
                break;
            case 3:
                btlFlags ^= 0x100000;
                break;
            case 4:
                btlFlags ^= 0x400000;
                break;
            case 5:
                btlFlags ^= 0x800000;
                break;
        }
    }
    if (btlPads[1].pressed & PAD_A) {
        switch (btlDebugCursor) {
            case 0:
                btlFlags ^= 0x200000;
                break;
            case 1:
                btlFlags ^= 0x40000;
                break;
            case 2:
                if (btlStartMode == 0) {
                    btlFlags ^= 0x20000;
                }
                break;
            case 3:
                btlFlags ^= 0x100000;
                break;
            case 4:
                btlFlags ^= 0x400000;
                break;
            case 5:
                btlFlags ^= 0x800000;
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
    if (btlFlags & 0x200000) {
        njPrint(AT(3, 9), STR_00167260);
    } else {
        njPrint(AT(3, 9), STR_00167270);
    }
    njPrint(AT(3, 10), STR_00167280);
    DbgBtlPrintOnOff(12, 10, btlFlags & 0x40000);
    njPrint(AT(3, 11), STR_00167290);
    DbgBtlPrintOnOff(11, 11, btlFlags & 0x20000);
    njPrint(AT(3, 12), STR_00167298);
    DbgBtlPrintOnOff(17, 12, (btlFlags >> 20 ^ 1) & 1);
    njPrint(AT(3, 13), STR_001672A8);
    DbgBtlPrintOnOff(12, 13, btlFlags & 0x400000);
    njPrint(AT(3, 14), STR_001672B8);
    DbgBtlPrintOnOff(12, 14, btlFlags & 0x800000);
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

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u32 colour;
} Corner;

/* Draws the grid. The colour passes through `x` in the second loop: nothing
 * reads it, and the disc's code needs it. */
void DbgBtlDrawGrid(void) {
    Corner v[4];
    s32 i;
    f32 x;
    v[0].z = (v[1].z = (v[2].z = (v[3].z = 1.0f)));
    v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFF006000)));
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
            v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFFC0C0C0)));
            v[1].x = (v[3].x = v[0].x + 2.0f);
            ((void (*)(Corner *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 0);
            v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFF006000)));
        } else {
            ((void (*)(Corner *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 0);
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
            v[0].colour = (v[1].colour = (v[2].colour = (v[3].colour = 0xFFC0C0C0)));
            v[1].y = (v[3].y = v[0].y + 2.0f);
            ((void (*)(Corner *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 0);
            x = (v[1].colour = (v[2].colour = (v[3].colour = 0xFF006000)));
            v[0].colour = x;
        } else {
            ((void (*)(Corner *, s32, s32)) (*((s32 *) 0x1005E4)))(v, 4, 0);
        }
    }
}

typedef struct {
    u8 pad0[0xC];
    u32 width;
    u32 height;
    u8 pad14[0x14];
} Image00114880;
typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[8];
    s32 unk10;
    s32 unk14;
    Image00114880 image;
    u16 loaded;
    u16 pad42;
} Texture00114880;
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 u;
    f32 v;
    u32 color;
} Corner00114880;

void BtlDebugTexturePage(void) {
    Corner00114880 corner[4];
    Texture00114880 *texture;
    Image00114880 *image;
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
            btlDebugUnit = (*(*((u32 **) 0x1020C0))) - 1;
        }
    } else
        if (btlPads[1].pressed & PAD_RIGHT) {
        if (btlPads[1].held & PAD_A) {
            btlDebugUnit += 10;
        } else {
            btlDebugUnit += 1;
        }
        if (btlDebugUnit >= (*(*((u32 **) 0x1020C0)))) {
            btlDebugUnit = 0;
        }
    }
    texture = *(*((Texture00114880 ***) 0x1020BC)); texture += btlDebugUnit;
    njPrint(AT(1, 7), STR_00167398);
    image = &texture->image;
    njPrint(AT(3, 9), STR_001673A0, btlDebugUnit, *(*((u32 **) 0x1020C0)));
    njPrint(AT(3, 10), STR_001673B0, texture->unk0);
    njPrint(AT(3, 11), STR_001673C0, texture->unk4);
    njPrint(AT(3, 12), STR_001673D0, texture->unk10);
    njPrint(AT(3, 13), STR_001673E0, image->width);
    njPrint(AT(3, 14), STR_001673F0, image->height);
    njPrint(AT(3, 15), STR_00167400, texture->loaded);
    if (texture->loaded == 0) {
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
    ((void (*)(Corner00114880 *, s32, s32, s32)) *(s32 *)njDrawTextureSlot)(corner, 4, texture->unk0, 1);
}

