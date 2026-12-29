/*
 * The memory card screen itself: the player's part (ports, the list, yes or
 * no), one step a frame, and the drawing of it.
 */
#include "common.h"
#include "slots.h"
#include "sys_vars.h"
#include "card.h"
#include "title_menu.h"

#define CARD_ROWS 6 /* of the list shown at once */

/* gCardCursor */
typedef struct {
    s32 line; /* of the list */
    s32 no;   /* the answer is No */
    s32 port;
} CardCursor;

typedef struct {
    MenuWindow w[4];
} Windows;

typedef union {
    s32 all;
    u8 c[4];
} Argb8;

extern CardPort *CardGetPort(s32 port);
extern void CardUpdate(s32 port, s32 line);
extern s32 CardGetState(void);
extern s32 CardAnalyzeSaveSize(void);
extern s32 CardLoadSlot(s32 port, s32 file);
extern s32 CardShowMessage(s32 kind);
extern void CardSetSaveData(s32 data);
extern void CardClosePort(s32 port);
extern void CardStartMount(s32 port);
extern s32 FadeBegin(s32 mode);
extern s32 SoundPlayEffect(s32 sound);
extern void CardReadSlotSummary(s32 port, s32 file);
extern s32 CardDrawKindMessage(s32 kind);
extern void CardScreenClose(void);
extern void CardDrawSaveName(CardSummary *file);
extern void CardDrawPortLabel(s32 port);
extern void CardDrawRow(s32 id, s32 slot);
extern void CardDrawCellColumn(s32 x, s32 y);
extern void CardSortByRank(s32 count, s32 *order);
extern CardDiskInfo *CardPortInfo(s32 port);
extern void TextDrawSjisProportional(s32 text, void *window, s32 page, s32 width);
extern void MenuDrawWindow(MenuWindow *win, s32 kind);
extern void MenuDrawWindowDivider(MenuWindow *win, s32 kind);
extern void DrawNumber(s32 value, NJS_SPRITE *sprite, f32 pri, s32 pad, u8 digits);
extern void DrawTriangle2DScaled(NJS_POINT2COL *poly, s32 n, s32 attr, f32 pri);
extern void MenuDrawTextCell(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n);
extern void MenuDrawCell(f32 x, f32 y, NJS_TEXANIM *tanim, s32 n);
extern void MenuDrawScreenIcon(s32 n, f32 x, f32 y);
extern void MenuDrawPortIcon(s32 n, f32 x, f32 y);
extern void MenuDrawHighlightBar(s32 width, s32 height, f32 x, f32 y);

void CardRowsDraw(void);
void CardDrawPlayTime(s32 time, f32 x, f32 y);
void CardDrawFaceLevel(NJS_POINT2 pos, s32 unused, s32 id, s32 value);

extern s32 gCardPortShown;
extern s32 gCardMessageRows;
extern s8 gTitleFading;
extern s32 gTitleResult;
extern Pad *titlePad;
extern s32 gCardLoadDelay; /* frames until the chosen file is loaded */
extern s32 gCardMode;
extern s32 gCardReadIndex; /* the file being read, counted from 1 */
extern s32 gTitleDebugMenu;
extern CardCursor gCardCursor;
extern s32 gCardScreenPhase;
extern CardSummary *gCardFileList;
extern s32 gCardSaveContents;
extern s32 gCardLoadFailedText; /* messages */
extern s32 gCardConfirmText;
extern s32 gCardLoadedText;
extern char gCardStateDebugFormat[];
extern s32 gCardLastState; /* the card state the screen last saw */
extern s32 gCardLoadStarted; /* the file has been read for loading */
extern s32 gCardListTop;
extern volatile s32 gMenuFrame;
extern Windows gCardWindowPlaces; /* the screen's four windows */
extern struct NJS_TEXLIST titleCardTexList;
extern struct NJS_TEXLIST titleCardTextTexList;
extern struct NJS_TEXLIST titleTextTexList;
extern NJS_TEXANIM gCardTextAnims[]; /* the menu's text cells */
extern NJS_TEXANIM gMenuDigitAnim[];
extern NJS_TEXANIM gMenuArrowAnim[];
extern NJS_TEXANIM gCardRowNameAnim;
extern NJS_TEXANIM gCardFaceAnimInit; /* a face */
extern NJS_TEXANIM gCardRowNumberAnim;
extern NJS_TEXANIM gCardRowLabelAnim;
extern void DrawSprite2D(NJS_SPRITE *, s32, f32, u32);

/* one frame of the screen */
void CardPageUpdate(void) {
    CardCursor unused;
    s32 rows = CARD_ROWS;
    s32 count = CARD_SAVES;
    s32 port;
    s32 line;
    s32 no;
    s32 mode;
    CardSummary *record;
    CardPort *card;
    s32 phase;
    s32 i;

    if (gTitleDebugMenu != 0) {
        count = CARD_DEBUG_SAVES;
    }
    record = gCardFileList;
    line = gCardCursor.line;
    no = gCardCursor.no;
    port = gCardCursor.port;
    mode = gCardMode;
    gCardPortShown = port;
    card = CardGetPort(port);
    if (mcStat(port) != 0) {
        CardUpdate(port, line);
        return;
    }
    phase = gCardScreenPhase;
    if (phase == CARD_PHASE_CHECK) {
        gCardReadIndex = 0;
        if (gCardLastState == CARD_LOADING && card->ready != 1) {
            CardDrawKindMessage(2);
            record->state = CARD_MSG_FAILED;
            gCardScreenPhase = CARD_PHASE_SHOWN;
            gCardLoadStarted = 0;
        } else {
            s32 now = CardGetState();

            if (now != CARD_DONE) {
                gCardLastState = now;
            }
        }
    } else if (phase == CARD_PHASE_READ) {
        if (gCardLoadStarted == 0) {
            if (gCardReadIndex == 0) {
                CardShowMessage(0);
                (*(void (**)(void *, s32, s32))memsetSlot)(gCardFileList, 0, count * sizeof(CardSummary));
            }
            if (gCardReadIndex <= count) {
                if (CardGetState() == CARD_DONE) {
                    if (gCardReadIndex != 0) {
                        record += gCardReadIndex - 1;
                        if (record->state == 0) {
                            record->state = CardAnalyzeSaveSize();
                        } else {
                            CardAnalyzeSaveSize();
                        }
                        CardReadSlotSummary(port, gCardReadIndex - 1);
                        record++;
                    }
                    if (gCardReadIndex < count) {
                        record->state = CardLoadSlot(port, gCardReadIndex);
                    }
                    gCardReadIndex++;
                }
                if (record->state == CARD_ERR_NO_CARD || record->state == CARD_ERR_DISCONNECTED) {
                    s32 error = record->state;

                    record = gCardFileList;
                    gCardScreenPhase = CARD_PHASE_LISTED;
                    record->state = error;
                    vmsLcdFrame = 0;
                }
            } else {
                gCardScreenPhase = CARD_PHASE_LISTED;
            }
        } else if (CardAnalyzeSaveSize() == 0) {
            if (gCardLoadDelay < 0) {
                TextDrawSjisProportional(gCardLoadedText, &titleCardTextTexList, 4, 0x200);
                gCardMessageRows = 1;
                gCardLoadDelay = 60;
            } else if (gCardLoadDelay != 0) {
                gCardLoadDelay--;
            } else {
                CardSetSaveData(gCardSaveContents);
                gCardScreenPhase = CARD_PHASE_CHECK;
                gTitleFading = -1;
                gTitleResult = 0x10000;
                FadeBegin(1);
                CardScreenClose();
            }
            return;
        } else {
            CardDrawKindMessage(2);
            record = gCardFileList;
            record->state = CARD_MSG_FAILED;
            gCardScreenPhase = CARD_PHASE_SHOWN;
            gCardLoadStarted = 0;
            TextDrawSjisProportional(gCardLoadFailedText, &titleCardTextTexList, 10, 0x200);
        }
    } else if (phase == CARD_PHASE_LISTED) {
        gCardLastState = CARD_DONE;
        gCardScreenPhase = CARD_PHASE_DRAW;
    } else if (phase == CARD_PHASE_DRAW) {
        if (record->state == CARD_ERR_NO_CARD || record->state == CARD_ERR_DISCONNECTED) {
            CardReadSlotSummary(port, 0);
        } else {
            CardRowsDraw();
            CardDrawSaveName(&gCardFileList[line]);
        }
        gCardScreenPhase++;
    } else if (phase == CARD_PHASE_SHOWN) {
        gCardScreenPhase = CARD_PHASE_IDLE;
    } else if (phase == CARD_PHASE_LOAD) {
        CardShowMessage(2);
        if (CardLoadSlot(port, line) == 0) {
            gCardLoadStarted = 1;
            gCardLastState = CARD_LOADING;
            gCardScreenPhase = CARD_PHASE_CHECK;
        } else {
            CardDrawKindMessage(2);
            record->state = CARD_MSG_FAILED;
            gCardScreenPhase = CARD_PHASE_SHOWN;
            TextDrawSjisProportional(gCardLoadFailedText, &titleCardTextTexList, 10, 0x200);
        }
    } else if (phase == CARD_PHASE_CHANGE_PORT) {
        gCardScreenPhase = CARD_PHASE_CHECK;
        CardShowMessage(0);
        CardDrawPortLabel(port);
        CardClosePort(port);
        CardStartMount(port);
    } else {
        gCardLastState = CARD_DONE;
        if (gTitleDebugMenu == 1 && (titlePad->held & 0x200)) {
            record = gCardFileList;
            record += gCardListTop;
            for (i = gCardListTop; i < gCardListTop + rows; i++, record++) {
                s32 above = gCardListTop - 3;

                (*(void (**)(s32, char *, s32))njPrintSlot)((i - above) | 0x20000, gCardStateDebugFormat, record->state);
            }
            record = gCardFileList;
        }
        if (record->state == CARD_MSG_UNREADABLE || record->state == CARD_MSG_FAILED) {
            if (titlePad->pressed & 2) {
                CardClosePort(port);
                CardStartMount(port);
                gCardScreenPhase = CARD_PHASE_CHECK;
                CardShowMessage(0);
            }
        } else if (record->state != CARD_ERR_NO_CARD && card->ready == 0) {
            mode = CARD_MODE_BROWSE;
            CardClosePort(port);
            CardStartMount(port);
            gCardScreenPhase = CARD_PHASE_CHECK;
            CardShowMessage(0);
            TextDrawSjisProportional(gCardLoadFailedText, &titleCardTextTexList, 10, 0x200);
            vmsLcdFrame = 0;
        } else if (record->state == CARD_ERR_NO_CARD && card->ready == 1) {
            mode = CARD_MODE_BROWSE;
            CardClosePort(port);
            CardStartMount(port);
            gCardScreenPhase = CARD_PHASE_CHECK;
            CardShowMessage(0);
            TextDrawSjisProportional(gCardLoadFailedText, &titleCardTextTexList, 10, 0x200);
        } else if (mode == CARD_MODE_BROWSE) {
            if (record->state != CARD_ERR_NO_CARD && record->state != CARD_ERR_DISCONNECTED) {
                if (titlePad->pressed & 4) {
                    if (gCardFileList[line].state == 0) {
                        TextDrawSjisProportional(gCardConfirmText, &titleCardTextTexList, 10, 0x200);
                        mode = CARD_MODE_CONFIRM;
                        SoundPlayEffect(2);
                        gCardLoadDelay = -1;
                    } else {
                        SoundPlayEffect(4);
                    }
                } else {
                    if (titlePad->pressed & 0x20) {
                        line++;
                    } else if (titlePad->pressed & 0x10) {
                        line--;
                    }
                    if (line < 0) {
                        line = count - 1;
                        gCardListTop = count - rows;
                        CardRowsDraw();
                    }
                    if (line >= count) {
                        line = 0;
                        gCardListTop = 0;
                        CardRowsDraw();
                    }
                    if (line >= gCardListTop + rows) {
                        gCardListTop++;
                        CardRowsDraw();
                    }
                    if (line < gCardListTop) {
                        gCardListTop--;
                        CardRowsDraw();
                    }
                    if (titlePad->pressed & 0x30) {
                        SoundPlayEffect(1);
                        CardDrawSaveName(&gCardFileList[line]);
                    }
                }
            } else if (titlePad->pressed & 0x34) {
                SoundPlayEffect(4);
            }
            if (!(titlePad->pressed & 0x34)) {
                if (titlePad->pressed & 2) {
                    SoundPlayEffect(3);
                    vmsLcdFrame = 0;
                    CardScreenClose();
                } else {
                    if (titlePad->pressed & 0x10000) {
                        port++;
                    }
                    if (titlePad->pressed & 0x20000) {
                        port--;
                    }
                    if (port < 0) {
                        port = 1;
                    }
                    if (port > 1) {
                        port = 0;
                    }
                    gCardPortShown = port;
                    if (titlePad->pressed & 0x30000) {
                        SoundPlayEffect(1);
                        gCardScreenPhase = CARD_PHASE_CHANGE_PORT;
                    }
                }
            }
        } else {
            if (titlePad->pressed & 0x40) {
                SoundPlayEffect(1);
                no = 0;
            } else if (titlePad->pressed & 0x80) {
                no = 1;
                SoundPlayEffect(1);
            } else if (titlePad->pressed & 4) {
                SoundPlayEffect(2);
                if (no == 0) {
                    gCardScreenPhase = CARD_PHASE_LOAD;
                } else {
                    TextDrawSjisProportional(gCardLoadFailedText, &titleCardTextTexList, 10, 0x200);
                }
                mode = CARD_MODE_BROWSE;
            } else if (titlePad->pressed & 2) {
                TextDrawSjisProportional(gCardLoadFailedText, &titleCardTextTexList, 10, 0x200);
                mode = CARD_MODE_BROWSE;
                SoundPlayEffect(3);
            }
        }
    }
    gCardCursor.line = line;
    gCardMode = mode;
    gCardCursor.no = no;
    gCardCursor.port = port;
    gCardPortShown = port;
    CardUpdate(port, line);
    if (gCardScreenPhase != CARD_PHASE_IDLE) {
        if (vmsLcdFrame == 0) {
            vmsLcdFrame = 3;
        }
    } else if ((u32)vmsLcdFrame >= 3) {
        vmsLcdFrame = 0;
    }
}

/* redraws the rows of the list into their textures */
void CardRowsDraw(void) {
    CardSummary *record;
    s32 slot;
    s32 i;

    record = gCardFileList;
    record += gCardListTop;
    for (i = gCardListTop, slot = 0; i < gCardListTop + CARD_ROWS; i++, record++, slot++) {
        switch (record->state) {
        case 0:
            CardDrawRow(i, slot);
            break;
        case -0xFB:
            CardDrawRow(i + 0x3000, slot);
            break;
        case -0xBF:
            CardDrawRow(i + 0x5000, slot);
            break;
        case -0xF9:
        case -0xF5:
            CardDrawRow(i + 0x4000, slot);
            break;
        default:
            CardDrawRow(i + 0x5000, slot);
            break;
        }
    }
}

/* draws a time in seconds as h:mm:ss */
void CardDrawPlayTime(s32 time, f32 x, f32 y) {
    NJS_SPRITE sprite;

    sprite.tlist = &titleCardTexList;
    sprite.tanim = gMenuDigitAnim;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.y = y;
    sprite.p.z = 0;
    sprite.p.x = x;
    if (time >= 3600) {
        DrawNumber(time / 3600, &sprite, -16.0f, 0, 3);
        DrawSprite2D(&sprite, 0x13, -16.0f, 0x22);
        sprite.p.x += 12.0f;
    } else {
        sprite.p.x += 48.0f;
    }
    if (time >= 60) {
        if (time >= 3600) {
            DrawNumber(time / 60 % 60, &sprite, -16.0f, 2, 2);
        } else {
            DrawNumber(time / 60 % 60, &sprite, -16.0f, 0, 2);
        }
        DrawSprite2D(&sprite, 0x13, -16.0f, 0x22);
        sprite.p.x += 12.0f;
    } else {
        sprite.p.x += 36.0f;
    }
    DrawNumber(time % 60, &sprite, -16.0f, 2, 2);
}

/* draws one party member: face, name and level */
void CardDrawFaceLevel(NJS_POINT2 pos, s32 unused, s32 id, s32 value) {
    NJS_SPRITE sprite;
    NJS_TEXANIM anim = gCardFaceAnimInit;

    anim.texid = id;
    sprite.tlist = &titleTextTexList;
    sprite.tanim = &anim;
    sprite.sx = 0.5f;
    sprite.sy = 0.5f;
    sprite.p.x = pos.x;
    sprite.ang = 0;
    sprite.p.z = 0;
    sprite.p.y = pos.y;
    DrawSprite2D(&sprite, 0, -16.0f, 0x22);
    sprite.tlist = &titleCardTexList;
    sprite.tanim = &gCardRowNameAnim;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.x += 52.0f;
    sprite.p.y += 8.0f;
    DrawSprite2D(&sprite, id, -15.9f, 0x22);
    sprite.tlist = &titleCardTexList;
    sprite.tanim = &gCardRowLabelAnim;
    sprite.p.y += 24.0f;
    DrawSprite2D(&sprite, 6, -15.9f, 0x22);
    sprite.tanim = &gCardRowNumberAnim;
    sprite.p.x += 36.0f;
    DrawNumber(value, &sprite, -15.8f, 1, 2);
}

/* Draws the save file screen: the card ports, the list of files and the chosen
 * file's party. */
void TitleDrawLoadScreen(void) {
    NJS_SPRITE sprite;
    Windows windows = gCardWindowPlaces;
    s32 list[4];
    NJS_POINT2 pos;
    NJS_POINT2COL poly;
    NJS_POINT2 points[4];
    Argb8 colors[4];
    u32 uv[4];
    CardDiskInfo *disk;
    s32 mode;
    s32 line;
    s32 column = gCardCursor.no;
    s32 slot;
    u32 time;
    s32 id;
    s32 state;
    s32 i;
    s32 n;
    s32 value;
    f32 y;

    line = gCardCursor.line;
    slot = gCardCursor.port;
    mode = gCardMode;
    gMenuFrame++;
    sprite.tanim = gCardTextAnims;
    sprite.tlist = &titleCardTexList;
    sprite.ang = 0;
    sprite.sx = 1.0f;
    sprite.sy = 1.0f;
    sprite.p.z = 0;
    MenuDrawWindow(&windows.w[0], 0);
    MenuDrawWindowDivider(&windows.w[1], 0);
    MenuDrawWindowDivider(&windows.w[2], 0);
    MenuDrawWindowDivider(&windows.w[3], 0);
    MenuDrawScreenIcon(8, 32.0f, 40.0f);
    MenuDrawTextCell(70.0f, 44.0f, gCardTextAnims, 1);
    poly.col = colors;
    poly.p = points;
    poly.tex = uv;
    poly.num = 4;
    ((Argb8 *) poly.col)[0].all = 0x80000040;
    ((Argb8 *) poly.col)[1].all = 0x80000040;
    ((Argb8 *) poly.col)[2].all = 0x80000040;
    ((Argb8 *) poly.col)[3].all = 0x80000040;
    ((Argb8 *) poly.col)[0].c[3] *= 1.0;
    ((Argb8 *) poly.col)[1].c[3] *= 1.0;
    ((Argb8 *) poly.col)[2].c[3] *= 1.0;
    ((Argb8 *) poly.col)[3].c[3] *= 1.0;
    for (i = 0; i < 2; i++) {
        if (slot != i) {
            s32 x = (i >> 1) * 0x60;
            s32 offset = (i & 1) * 0x20;

            offset += 4;
            x += offset;
            x += 0xA0;
            poly.p[0].x = poly.p[2].x = x;
            poly.p[0].y = poly.p[1].y = 42.0f;
            poly.p[1].x = poly.p[3].x = poly.p[0].x + 21.0f;
            poly.p[2].y = poly.p[3].y = 66.0f;
            DrawTriangle2DScaled(&poly, 2, 0x62, -15.9f);
        }
    }
    for (i = 0; i < 2; i++) {
        s32 x = (i >> 1) * 0x60 + 0xE4;
        s32 y = (i & 1) * 0x20;

        MenuDrawPortIcon(i == 0 ? 7 : 1, y + x - 0x40, 42.0f);
    }
    MenuDrawTextCell(windows.w[0].x + 24.0f, windows.w[0].y + 4.0f, gCardTextAnims, 3);
    MenuDrawTextCell((windows.w[0].x + 154.0f) + 24.0f, windows.w[0].y + 4.0f, gCardTextAnims, 0xA);
    MenuDrawTextCell(windows.w[0].x + 336.0f, windows.w[0].y + 4.0f, gCardTextAnims, 4);
    MenuDrawTextCell((((windows.w[0].x + 336.0f) + 70.0f) + 48.0f) - 8.0f, windows.w[0].y + 6.0f, gCardTextAnims, 0xD);
    MenuDrawTextCell((((windows.w[0].x + 336.0f) + 98.0f) + 108.0f) - 8.0f, windows.w[0].y + 6.0f, gCardTextAnims, 0xD);
    sprite.p.x = ((windows.w[0].x + 336.0f) + 132.0f) - 72.0f;
    y = windows.w[0].y + 4.0f;
    sprite.p.y = y;
    disk = CardPortInfo(slot);
    sprite.tlist = &titleCardTexList;
    sprite.tanim = gMenuDigitAnim;
    DrawNumber(disk->freeClusters >> 1, &sprite, -16.0f, 2, 4);
    sprite.p.x += 28.0f;
    DrawSprite2D(&sprite, 0xC, -16.0f, 0x22);
    sprite.p.x += 12.0f;
    DrawNumber(disk->totalClusters >> 1, &sprite, -16.0f, 2, 4);
    sprite.tanim = gCardTextAnims;
    sprite.tlist = &titleCardTextTexList;
    gCardTextAnims[8].texid = 4;
    if (gCardScreenPhase != CARD_PHASE_IDLE) {
        if (gCardScreenPhase < CARD_PHASE_LISTED) {
            CardDrawCellColumn(windows.w[0].x + 72.0f, windows.w[0].y + 48.0f + 12.0f);
        }
        return;
    }
    state = gCardFileList->state;
    if ((u32)(state - CARD_MSG_UNREADABLE) < 2) {
        y = windows.w[0].y + 48.0f;
        CardDrawCellColumn(windows.w[0].x + 72.0f, y + 12.0f);
        MenuDrawCell(windows.w[0].x + 480.0f, (windows.w[0].y + 312.0f) - 4.0f, gMenuDigitAnim, 0x20);
        MenuDrawTextCell(windows.w[0].x + 432.0f, (windows.w[0].y + 312.0f) - 4.0f, gCardTextAnims, 0xC);
    } else if ((state == CARD_ERR_NO_CARD) || (state == CARD_ERR_DISCONNECTED)) {
        CardDrawCellColumn(windows.w[0].x + 72.0f, windows.w[0].y + 48.0f + 12.0f);
        if (gCardScreenPhase == CARD_PHASE_IDLE) {
            MenuDrawCell((windows.w[0].x - 24.0f) - __builtin_fabsf(((f32) (gMenuFrame % 24)) - 12.0f), windows.w[0].y, gMenuArrowAnim, 0);
            MenuDrawCell(((windows.w[0].x + windows.w[0].width) - 12.0f) + __builtin_fabsf(((f32) (gMenuFrame % 24)) - 12.0f), windows.w[0].y, gMenuArrowAnim, 1);
        }
    } else {
        if (gCardFileList[line].state == 0) {
            sprite.p.x = windows.w[0].x + 24.0f;
            sprite.p.y = windows.w[0].y + 216.0f;
            DrawSprite2D(&sprite, 7, -16.0f, 0x22);
        }
        for (i = 0; i < CARD_ROWS; i++) {
            sprite.tlist = &titleCardTexList;
            sprite.tanim = gMenuDigitAnim;
            sprite.p.x = windows.w[0].x;
            if ((mode & 0xF) == 1) {
                sprite.p.y = (windows.w[0].y + 48.0f) + ((f32) (i * 0x48));
            } else {
                sprite.p.y = windows.w[0].y + 48.0f + (f32)(i * 0x18);
            }
            DrawNumber((gCardListTop + i) + 1, &sprite, -16.0f, 1, 2);
            DrawSprite2D(&sprite, 0x13, -16.0f, 0x22);
            sprite.p.x += 12.0f;
            sprite.tlist = &titleCardTextTexList;
            sprite.tanim = gCardTextAnims;
            DrawSprite2D(&sprite, 8, -16.0f, 0x22);
            if (gCardFileList[gCardListTop + i].state == 0) {
                time = (u32)gCardFileList[gCardListTop + i].playFrames / 30;
                if ((mode & 0xF) == 1) {
                    sprite.p.y = windows.w[0].y + 48.0f + (f32)(i * 0x48);
                } else {
                    sprite.p.y = windows.w[0].y + 48.0f + (f32)(i * 0x18);
                }
                CardDrawPlayTime(time, (windows.w[0].x + 456.0f) + 12.0f, sprite.p.y);
            }
            if (((mode & 0xF) == 1) && (i > 0)) {
                break;
            }
            gCardTextAnims[8].texid++;
        }
        if ((mode & 0xF) == 1) {
            MenuDrawHighlightBar(0x240, 0x48, windows.w[0].x, (windows.w[0].y + 48.0f) + ((f32) ((line - gCardListTop) * 0x48)));
        } else {
            MenuDrawHighlightBar(0x240, 0x18, windows.w[0].x, (windows.w[0].y + 48.0f) + ((f32) ((line - gCardListTop) * 0x18)));
        }
        sprite.tlist = &titleCardTextTexList;
        sprite.tanim = gCardTextAnims;
        if ((mode & 0xF0) == 0x10) {
            {
                MenuDrawTextCell(windows.w[0].x, (windows.w[0].y + 312.0f) - 4.0f, gCardTextAnims, 9);
            }
            if (mode == CARD_MODE_CONFIRM) {
                MenuDrawTextCell(windows.w[0].x + 432.0f, (windows.w[0].y + 312.0f) - 4.0f, gCardTextAnims, 6);
                MenuDrawHighlightBar((column != 0) ? (0x18) : (0x24), 0x18, (windows.w[0].x + 432.0f) + ((f32) (column * 0x30)), (windows.w[0].y + 312.0f) - 4.0f);
            } else {
                MenuDrawTextCell(windows.w[0].x + 384.0f, (windows.w[0].y + 312.0f) - 4.0f, gCardTextAnims, 6);
                MenuDrawHighlightBar((column != 0) ? (0x18) : (0x24), 0x18, (windows.w[0].x + 384.0f) + ((f32) (column * 0x30)), (windows.w[0].y + 312.0f) - 4.0f);
            }
        } else {
            MenuDrawTextCell(windows.w[0].x, (windows.w[0].y + 312.0f) - 4.0f, gCardTextAnims, 9);
        }
        if ((mode == CARD_MODE_BROWSE) || (mode == CARD_MODE_CONFIRM)) {
            time = (u32)gCardFileList[line].playFrames / 30;
            n = 0;
            for (i = 0; i < 8; i++) {
                if (((gCardFileList[line].members >> (7 - i)) & 1) && (!((gCardFileList[line].away >> (7 - i)) & 1))) {
                    list[n++] = i;
                }
            }
        } else {
            sprite.p.x = windows.w[0].x + 24.0f;
            sprite.p.y = windows.w[0].y + 264.0f;
            DrawSprite2D(&sprite, 5, -16.0f, 0x22);
        }
        if (n != 0) {
            CardDrawPlayTime(time, (windows.w[0].x + 456.0f) + 12.0f, windows.w[0].y + 216.0f);
        }
        CardSortByRank(n, list);
        for (i = 0; i < n; i++) {
            if ((mode == CARD_MODE_BROWSE) || (mode == CARD_MODE_CONFIRM)) {
                id = list[i];
                value = (s8)gCardFileList[line].levels[id];
            }
            pos.x = (windows.w[0].x + 48.0f) + (i * 132.0f);
            pos.y = windows.w[0].y + 240.0f;
            CardDrawFaceLevel(pos, i, id, value);
        }
        MenuDrawCell((windows.w[0].x - 24.0f) - __builtin_fabsf(((f32) (gMenuFrame % 24)) - 12.0f), windows.w[0].y, gMenuArrowAnim, 0);
        MenuDrawCell(((windows.w[0].x + windows.w[0].width) - 12.0f) + __builtin_fabsf(((f32) (gMenuFrame % 24)) - 12.0f), windows.w[0].y, gMenuArrowAnim, 1);
    }
}
