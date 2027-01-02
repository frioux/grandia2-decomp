/*
 * Score 0, but partly stand-in: what the original had in three places is unknown.
 * They are marked STAND-IN below: `x`, the two tests in front of the search for
 * the selected place, and the 64 bits of `places`.
 * - The disc loads the place count twice (for the guard and after it) though
 *   nothing changed it. With a 32-bit `places` the second load becomes a copy.
 * - The tests set only what is set again before it is read, so they leave no
 *   code, but they are branches while registers are given out (see movDrawFrame
 *   in parked/main): the float read `x` gives the float and address registers,
 *   the arithmetic keeps the selected place out of $a0, and with less code in
 *   the arms two addresses of step 5 exchange registers.
 * Without the tests the best score was 70, with a do-while(0) round the guard.
 */
#include "common.h"
#include "field_draw.h"
#include "field_text.h"
#include "field_heap.h"
#include "field_read.h"
#include "slots.h"

typedef f32 Spot[8][2];

typedef struct {
    f32 x;
    f32 y;
    f32 toX;
    f32 toY;
} Scroll;

typedef struct {
    NJS_POINT2 trail[16];
    NJS_POINT2 target;
    NJS_POINT2 base;
} Cursor;

/* the steps of opening the map, one a frame */
enum {
    OPEN_SETUP,        /* state and buffers */
    OPEN_REQUEST,      /* ask for the neighbour table */
    OPEN_RECEIVE,      /* wait for it and copy it out of the read buffer */
    OPEN_IDLE_3,
    OPEN_IDLE_4,
    OPEN_TEXTURES,     /* textures for the place names */
    OPEN_NAMES,        /* draw the names and place the cursor */
    OPEN_DONE
};

#define PLACE_COUNT 8           /* places a map can have */
#define PLACE_LIST_SIZE 0x40
#define TRAIL_LENGTH 16
#define NAME_BUFFER_SIZE 0x50
#define NAME_CLEAR_SIZE 0x40    /* how much of it is cleared first */

/* where the neighbour table is: partition and file number */
#define LINKS_PARTITION 0xA3
#define LINKS_FILE 0
#define COPY_BLOCK_SHIFT 5      /* njMemCopy32 counts 32-byte blocks */

/* script variables */
#define VAR_MAP 0x102           /* low 4 bits: which map */
#define VAR_PLACE 0x104         /* the place the party is at */

/* two bits a place, high bits first: known, then open */
#define PLACE_KNOWN(i) ((gSaveSystemFlags6Ptr[(i) / 4] >> (7 - (((i) * 2) & 7))) & 1)
#define PLACE_OPEN(i) ((gSaveSystemFlags6Ptr[(i) / 4] >> (7 - ((((i) * 2) + 1) & 7))) & 1)

#define NAME_TEXTURE_INDEX 0x8A100000
#define NAME_WIDTH 0x200
#define NAME_HEIGHT 0x20
#define GLYPH_SIZE 0x18
#define HIGHLIGHT_PAGE 8        /* the highlighted names follow the plain ones */

/* gMsgTextColor values for the names */
#define NAME_COLOR_OPEN 0xF
#define NAME_COLOR_CLOSED 0xE
#define NAME_COLOR_HIGHLIGHT 0x3F

#define CURSOR_HEIGHT 80.0f     /* the cursor stands this far above its place */

/* message number of the name of place i */
#define MSG_PLACE_NAME(i) (0xE001 + (i))

extern s8 gAreaMapOpenStep;
extern s32 gFieldMenuDir;
extern f32 gAreaMapCursorAlpha;
extern f32 gAreaMapCursorRed;
extern f32 gAreaMapCursorGreen;
extern f32 gAreaMapCursorBlue;
extern s32 gAreaMapCursorPhase;
extern u8 *gAreaMapLinks;
extern Cursor gAreaMapCursor;
extern Spot gAreaMapSpots[];
extern u8 gTextEdgeStyle;
extern u8 *gSaveSystemFlags6Ptr;
extern u8 gMsgTextColor;
extern u8 *gTextWork;
extern NJS_TEXINFO *gTextTexInfo;
extern NJS_TEXNAME gMenuTextTexNames[];
extern NJS_TEXLIST gMenuTextTexList;
extern s32 *gAreaMapPlaceList;
extern s32 *gAreaMapPlaceOpen;
extern s32 *gAreaMapWork;
extern s32 gAreaMapPlaceCount;
extern s32 gAreaMapPlaceNameCount;
extern s32 gAreaMapSelected;
extern s32 gAreaMapShown;
extern Scroll gMenuScroll;
extern s32 gAreaMapChosen;
extern s32 gAreaMapReads[];
extern s32 gAreaMapPlaceNameLengths[];
extern u32 ScriptVarRead(u8 width, u16 offset);
extern s32 MsgTextCopy(u16 id, u8 *out, s32 boxed);
extern s32 MenuLoadTexture(NJS_TEXLIST *list);
extern void MenuScreenFade(s32 flag);

/* Opens the area map, the picture of places to travel to: called once a frame,
 * true when it is open. */
s32 AreaMapOpen(void) {
    u8 unused[0x40]; /* never used, but the frame has room for it */
    s32 highlighted = 0; /* highlighted names drawn */
    s32 i;
    s32 length;

    switch (gAreaMapOpenStep) {
        /* reset the cursor and view, allocate the lists */
        case OPEN_SETUP:
            gdFsSetDir(gFieldMenuDir);
            gAreaMapChosen = 0;
            gAreaMapShown = 1;
            gAreaMapCursorAlpha = 0.5f;
            gMenuScroll.x = gMenuScroll.y = 0.0f;
            gAreaMapCursorRed = 0.0f;
            gAreaMapCursorGreen = 0.0f;
            gAreaMapCursorBlue = 1.0f;
            gAreaMapPlaceList = FieldHeapAlloc(PLACE_LIST_SIZE);
            gAreaMapPlaceOpen = FieldHeapAlloc(PLACE_LIST_SIZE);
            gAreaMapWork = FieldHeapAlloc(PLACE_LIST_SIZE);
            memset(gAreaMapPlaceList, 0, PLACE_LIST_SIZE);
            memset(gAreaMapPlaceOpen, 0, PLACE_LIST_SIZE);
            memset(gAreaMapWork, 0, PLACE_LIST_SIZE);
            gAreaMapPlaceCount = gAreaMapPlaceNameCount = 0;
            gAreaMapSelected = ScriptVarRead(1, VAR_PLACE);
            gTextEdgeStyle = 1;
            gAreaMapOpenStep++;
            break;
        /* ask for the table of neighbouring places */
        case OPEN_REQUEST:
            gAreaMapReads[0] = FieldReadStart(LINKS_PARTITION, LINKS_FILE, FieldHeapAlloc);
            gAreaMapOpenStep++;
            break;
        /* once read, keep a copy sized in whole sectors */
        case OPEN_RECEIVE: {
            s32 read = gAreaMapReads[gAreaMapOpenStep - OPEN_RECEIVE];
            s32 size;
            void *copy;
            void *data;
            if (FieldReadState(read) != FIELD_READ_DONE) {
                break;
            }
            size = FieldReadSectors(read) << SECTOR_SHIFT;
            copy = FieldHeapAlloc(size);
            data = FieldReadData(read);
            njMemCopy32(copy, data, size >> COPY_BLOCK_SHIFT);
            FieldHeapFree(data);
            gAreaMapLinks = copy;
            FieldReadFree(read);
            gAreaMapOpenStep++;
            break;
        }
        /* two frames with nothing to do */
        case OPEN_IDLE_3:
            gAreaMapOpenStep++;
            break;
        case OPEN_IDLE_4:
            gAreaMapOpenStep++;
            break;
        /* a plain and a highlighted name texture per place */
        case OPEN_TEXTURES:
            for (i = 0; i < PLACE_COUNT * 2; i++) {
                njSetTextureInfo(&gTextTexInfo[i], gTextWork, MENU_TEXFMT, NAME_WIDTH, NAME_HEIGHT);
                njSetTextureName(&gMenuTextTexNames[i], &gTextTexInfo[i], NAME_TEXTURE_INDEX + i, TEXATTR_MEMORY);
            }
            gMenuTextTexList.textures = gMenuTextTexNames;
            gMenuTextTexList.nbTexture = PLACE_COUNT * 2;
            MenuLoadTexture(&gMenuTextTexList);
            gAreaMapOpenStep++;
            break;
        /* draw each known name twice, plain and highlighted, then put the
         * cursor over the selected place */
        case OPEN_NAMES: {
            s32 *list;
            s32 *open;
            s32 j;
            s32 placeCount;
            s64 places; /* STAND-IN: 64 bits, see above */
            f32 x;      /* STAND-IN */

            list = gAreaMapPlaceList;
            open = gAreaMapPlaceOpen;
            for (i = 0; i < PLACE_COUNT; i++) {
                if (PLACE_KNOWN(i)) {
                    u8 name[NAME_BUFFER_SIZE];
                    TextRender render;
                    u8 unused[0x40]; /* as above */

                    *list++ = i;
                    if (PLACE_OPEN(i)) {
                        *open++ = 1;
                        gMsgTextColor = NAME_COLOR_OPEN;
                    } else {
                        *open++ = 0;
                        gMsgTextColor = NAME_COLOR_CLOSED;
                    }
                    memset(name, 0, NAME_CLEAR_SIZE);
                    length = MsgTextCopy(MSG_PLACE_NAME(i), name, 1);
                    gAreaMapPlaceNameLengths[gAreaMapPlaceNameCount] = length;
                    render.page = gAreaMapPlaceCount;
                    render.width = length * GLYPH_SIZE;
                    render.texture = &gMenuTextTexList;
                    render.stride = TEXT_STRIDE;
                    render.height = GLYPH_SIZE;
                    render.x = 0;
                    render.y = 0;
                    render.text = name;
                    TextRenderSjisString(&render, length);
                    gAreaMapPlaceCount++;
                    gAreaMapPlaceNameCount++;
                }
            }
            for (i = 0; i < PLACE_COUNT; i++) {
                if (PLACE_KNOWN(i)) {
                    u8 name[NAME_BUFFER_SIZE];
                    TextRender render;
                    u8 unused[0x40]; /* as above */

                    gMsgTextColor = NAME_COLOR_HIGHLIGHT;
                    memset(name, 0, NAME_CLEAR_SIZE);
                    length = MsgTextCopy(MSG_PLACE_NAME(i), name, 1);
                    render.texture = &gMenuTextTexList;
                    render.page = highlighted;
                    render.page += HIGHLIGHT_PAGE;
                    render.width = length * GLYPH_SIZE;
                    render.height = GLYPH_SIZE;
                    render.x = 0;
                    render.y = 0;
                    render.stride = TEXT_STRIDE;
                    render.text = name;
                    TextRenderSjisString(&render, length);
                    /* highlighted++, which compiles differently in any shorter form */
                    length = highlighted;
                    length++;
                    highlighted = length;
                }
            }
            gMsgTextColor = NAME_COLOR_OPEN;
            gMenuScroll.toX = gMenuScroll.toY = gMenuScroll.x = gMenuScroll.y = 0.0f;
            gAreaMapCursorPhase = 0;
            gAreaMapCursor.base.x = gAreaMapCursor.target.x = gAreaMapCursor.trail[0].x =
                (gAreaMapSpots[ScriptVarRead(1, VAR_MAP) & 0xF][gAreaMapSelected][0] - gMenuScroll.x) - 0.0f;
            gAreaMapCursor.base.y = gAreaMapCursor.target.y = gAreaMapCursor.trail[0].y =
                (gAreaMapSpots[ScriptVarRead(1, VAR_MAP) & 0xF][gAreaMapSelected][1] - gMenuScroll.y) - CURSOR_HEIGHT;
            x = gAreaMapCursorAlpha; /* STAND-IN */
            places = gAreaMapPlaceCount;
            list = gAreaMapPlaceList;
            open = gAreaMapPlaceOpen;
            j = 0;
            if (places > 0) {
                placeCount = gAreaMapPlaceCount;
                /* STAND-IN: dead test */
                if (x > 0.0f) {
                    i = 0;
                    length = 1;
                    places = 0;
                }
                /* STAND-IN: dead test */
                if (gAreaMapChosen % 4 > 1) {
                    i = placeCount * 2 + 1;
                    length = i * 3;
                    places = length - 4;
                }
                /* if the selected place is open, move the cursor right by a quarter
                 * of a glyph for each character of its name */
                do {
                    if (*list == gAreaMapSelected && open[j] != 0) {
                        gAreaMapCursor.target.x = gAreaMapCursor.base.x = gAreaMapCursor.trail[0].x =
                            gAreaMapCursor.trail[0].x + gAreaMapPlaceNameLengths[j] * (GLYPH_SIZE / 4);
                        break;
                    }
                    list++;
                    j++;
                } while (j < placeCount);
            }
            for (i = 1; i < TRAIL_LENGTH; i++) {
                gAreaMapCursor.trail[i].x = gAreaMapCursor.trail[0].x;
                gAreaMapCursor.trail[i].y = gAreaMapCursor.trail[0].y;
            }
            gAreaMapOpenStep++;
            break;
        }
    }
    if (gAreaMapOpenStep == OPEN_DONE) {
        gAreaMapOpenStep = OPEN_SETUP;
        MenuScreenFade(0);
        return 1;
    }
    return 0;
}
