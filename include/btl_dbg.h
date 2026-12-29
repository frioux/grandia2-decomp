/* The battle's debug menu, worked by the controller in port 2: a page is a
 * function that reads the buttons and prints itself each frame. */
#ifndef BTL_DBG_H
#define BTL_DBG_H

#include "common.h"
#include "slots.h"
#include "btl_pad.h"

extern volatile s32 btlFlags;

/* The page shown, in btlFlags: each digit chooses in one level of menus */
#define DBG_PAGE 0xFFFF
#define DBG_MENU 0x1000
#define DBG_ENV 0x1100
#define DBG_CAMERA 0x1110
#define DBG_ENV_LIGHT 0x1120
#define DBG_FIELD 0x1130
#define DBG_FOG 0x1140
#define DBG_TRACE_COLOR 0x1150
#define DBG_ENCOUNT 0x1160
#define DBG_CHAR 0x1200
#define DBG_CHAR_WORK 0x1210
#define DBG_CHAR_PARAM 0x1220
#define DBG_CHAR_SKILL 0x1230
#define DBG_ETC 0x1300
#define DBG_ITEM_DATA 0x1310
#define DBG_MAGIC_DATA 0x1320
#define DBG_SWITCH 0x1400
#define DBG_DISPLAY 0x1410
#define DBG_TEXTURE 0x1420
#define DBG_TEST 0x1430
#define DBG_SCREEN_FX 0x1431
#define DBG_MOVIE 0x1432
#define DBG_SOUND 0x1433
#define DBG_GRID 0x1434

extern s32 btlDebugItem;        /* the sub-page */
extern s32 btlDebugCursor;      /* the line */
extern s32 btlDebugUnit;        /* the unit, light, texture... */
extern s32 btlDebugColumn[4];

/* where a line of text begins, in letters */
#define AT(column, line) ((column) << 16 | (line))

/* Up and down move the cursor over so many lines, round the ends. */
#define DBG_MOVE_CURSOR(lines) \
    if (btlPads[1].pressed & PAD_UP) { \
        if (--btlDebugCursor < 0) { \
            btlDebugCursor = (lines) - 1; \
        } \
    } else if (btlPads[1].pressed & PAD_DOWN) { \
        if (++btlDebugCursor >= (lines)) { \
            btlDebugCursor = 0; \
        } \
    }

/* What left and right change a value by; ten times with A held. */
#define DBG_STEP(step) \
    step = 1.0f; \
    if (btlPads[1].held & PAD_A) { \
        step = 10.0f; \
    } \
    if (btlPads[1].pressed & PAD_LEFT) { \
        step = -step; \
    }

#define DBG_OPEN_PAGE(page) \
    btlDebugItem = 0; \
    btlDebugUnit = 0; \
    btlFlags |= page; \
    btlDebugCursor = 0

extern void DbgBtlPrintCursor(s16 x, s32 y);
extern void DbgBtlPrintOnOff(s16 x, s32 y, s32 on);
extern void DbgBtlMenuUpdate(void);

extern void DbgBtlEnvMenu(void);
extern void DbgBtlCameraPage(void);
extern void DbgBtlEnvLightPage(void);
extern void DbgBtlFieldPage(void);
extern void DebugEnvPage(void);
extern void DbgBtlTraceColorPage(void);
extern s32 DebugEncountPage(void);
extern void DbgBtlCharMenu(void);
extern void DbgBtlCharWorkPage(void);
extern void DbgBtlCharParamPage(void);
extern void DbgBtlParTestPage(void);
extern void DebugEtcMenu(void);
extern void DebugItemDataPage(void);
extern void DebugMagicDataPage(void);
extern void DbgBtlSwitchMenu(void);
extern void DebugDisplayPage(void);
extern void BtlDebugTexturePage(void);
extern void DbgBtlTestMenu(void);
extern void DbgBtlScreenFxPage(void);
extern void DbgBtlMoviePage(void);
extern void SoundTest(void);
extern void DbgBtlDrawGrid(void);

#endif
